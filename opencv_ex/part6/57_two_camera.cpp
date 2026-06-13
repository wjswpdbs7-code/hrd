#include <algorithm>
#include <atomic>
#include <cerrno>
#include <chrono>
#include <cstring>
#include <fcntl.h>
#include <iostream>
#include <linux/videodev2.h>
#include <mutex>
#include <string>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/select.h>
#include <thread>
#include <unistd.h>
#include <vector>

#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>

using namespace std;
using namespace cv;

static int getenvInt(const char *name, int fallback)
{
    const char *value = getenv(name);
    if (!value || !*value)
        return fallback;
    try { return stoi(value); } catch (...) { return fallback; }
}

static string getenvString(const char *name, const string &fallback)
{
    const char *value = getenv(name);
    return (value && *value) ? string(value) : fallback;
}

static int xioctl(int fd, unsigned long request, void *arg)
{
    int r;
    do {
        r = ioctl(fd, request, arg);
    } while (r == -1 && errno == EINTR);
    return r;
}

struct Buffer
{
    void *start = nullptr;
    size_t length = 0;
};

class V4L2Camera
{
public:
    string label;
    string device;
    int width;
    int height;
    int fpsTarget;
    bool useYuyv;

    atomic<bool> opened{false};
    atomic<bool> firstFrame{false};
    atomic<bool> failed{false};
    atomic<double> fps{0.0};
    string error;

    mutex frameMutex;
    Mat latestFrame;

    V4L2Camera(string label_, string device_, int width_, int height_, int fpsTarget_, bool useYuyv_)
        : label(std::move(label_)), device(std::move(device_)), width(width_), height(height_), fpsTarget(fpsTarget_), useYuyv(useYuyv_) {}

    ~V4L2Camera() { closeCamera(); }

    bool openCamera()
    {
        fd = open(device.c_str(), O_RDWR | O_NONBLOCK, 0);
        if (fd < 0)
        {
            error = string("open failed: ") + strerror(errno);
            failed = true;
            return false;
        }

        v4l2_capability cap{};
        if (xioctl(fd, VIDIOC_QUERYCAP, &cap) < 0)
        {
            error = string("VIDIOC_QUERYCAP failed: ") + strerror(errno);
            failed = true;
            return false;
        }
        if (!(cap.capabilities & V4L2_CAP_VIDEO_CAPTURE) || !(cap.capabilities & V4L2_CAP_STREAMING))
        {
            error = "device is not a streaming video capture node";
            failed = true;
            return false;
        }

        setControl(V4L2_CID_EXPOSURE_AUTO_PRIORITY, 0); // dynamic framerate off: 30fps 유지에 중요
        if (getenvInt("CAM_AUTO_EXPOSURE", 0) == 0)
        {
            setControl(V4L2_CID_EXPOSURE_AUTO, V4L2_EXPOSURE_MANUAL);
            setControl(V4L2_CID_EXPOSURE_ABSOLUTE, getenvInt("CAM_EXPOSURE", 120));
            setControl(V4L2_CID_GAIN, getenvInt("CAM_GAIN", 80));
        }
        setControl(V4L2_CID_FOCUS_AUTO, 0);
        setControl(V4L2_CID_FOCUS_ABSOLUTE, getenvInt("CAM_FOCUS", 30));
        setControl(V4L2_CID_POWER_LINE_FREQUENCY, getenvInt("CAM_POWER_LINE", 2));

        v4l2_format fmt{};
        fmt.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
        fmt.fmt.pix.width = width;
        fmt.fmt.pix.height = height;
        fmt.fmt.pix.pixelformat = useYuyv ? V4L2_PIX_FMT_YUYV : V4L2_PIX_FMT_MJPEG;
        fmt.fmt.pix.field = V4L2_FIELD_NONE;
        if (xioctl(fd, VIDIOC_S_FMT, &fmt) < 0)
        {
            error = string("VIDIOC_S_FMT failed: ") + strerror(errno);
            failed = true;
            return false;
        }
        pixelFormat = fmt.fmt.pix.pixelformat;
        width = fmt.fmt.pix.width;
        height = fmt.fmt.pix.height;

        v4l2_streamparm parm{};
        parm.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
        parm.parm.capture.timeperframe.numerator = 1;
        parm.parm.capture.timeperframe.denominator = fpsTarget;
        xioctl(fd, VIDIOC_S_PARM, &parm);

        v4l2_requestbuffers req{};
        req.count = 4;
        req.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
        req.memory = V4L2_MEMORY_MMAP;
        if (xioctl(fd, VIDIOC_REQBUFS, &req) < 0 || req.count < 2)
        {
            error = string("VIDIOC_REQBUFS failed: ") + strerror(errno);
            failed = true;
            return false;
        }

        buffers.resize(req.count);
        for (size_t i = 0; i < buffers.size(); ++i)
        {
            v4l2_buffer buf{};
            buf.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
            buf.memory = V4L2_MEMORY_MMAP;
            buf.index = i;
            if (xioctl(fd, VIDIOC_QUERYBUF, &buf) < 0)
            {
                error = string("VIDIOC_QUERYBUF failed: ") + strerror(errno);
                failed = true;
                return false;
            }
            buffers[i].length = buf.length;
            buffers[i].start = mmap(nullptr, buf.length, PROT_READ | PROT_WRITE, MAP_SHARED, fd, buf.m.offset);
            if (buffers[i].start == MAP_FAILED)
            {
                error = string("mmap failed: ") + strerror(errno);
                failed = true;
                return false;
            }
        }

        for (size_t i = 0; i < buffers.size(); ++i)
        {
            v4l2_buffer buf{};
            buf.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
            buf.memory = V4L2_MEMORY_MMAP;
            buf.index = i;
            if (xioctl(fd, VIDIOC_QBUF, &buf) < 0)
            {
                error = string("VIDIOC_QBUF failed: ") + strerror(errno);
                failed = true;
                return false;
            }
        }

        v4l2_buf_type type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
        if (xioctl(fd, VIDIOC_STREAMON, &type) < 0)
        {
            error = string("VIDIOC_STREAMON failed: ") + strerror(errno);
            failed = true;
            return false;
        }

        streaming = true;
        opened = true;
        cout << label << " opened " << device << " actual=" << width << "x" << height
             << " fourcc=" << fourccName(pixelFormat) << " target=" << fpsTarget << "fps" << endl;
        return true;
    }

    bool readFrame(Mat &out)
    {
        if (fd < 0 || !streaming)
            return false;

        fd_set fds;
        FD_ZERO(&fds);
        FD_SET(fd, &fds);
        timeval tv{};
        tv.tv_sec = 0;
        tv.tv_usec = 500000;

        int r = select(fd + 1, &fds, nullptr, nullptr, &tv);
        if (r <= 0)
            return false;

        v4l2_buffer buf{};
        buf.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
        buf.memory = V4L2_MEMORY_MMAP;
        if (xioctl(fd, VIDIOC_DQBUF, &buf) < 0)
        {
            if (errno == EAGAIN)
                return false;
            error = string("VIDIOC_DQBUF failed: ") + strerror(errno);
            failed = true;
            return false;
        }

        bool ok = false;
        if (pixelFormat == V4L2_PIX_FMT_MJPEG)
        {
            Mat raw(1, static_cast<int>(buf.bytesused), CV_8UC1, buffers[buf.index].start);
            out = imdecode(raw, IMREAD_COLOR);
            ok = !out.empty();
        }
        else if (pixelFormat == V4L2_PIX_FMT_YUYV)
        {
            Mat yuyv(height, width, CV_8UC2, buffers[buf.index].start);
            cvtColor(yuyv, out, COLOR_YUV2BGR_YUYV);
            ok = !out.empty();
        }

        if (xioctl(fd, VIDIOC_QBUF, &buf) < 0)
        {
            error = string("VIDIOC_QBUF requeue failed: ") + strerror(errno);
            failed = true;
        }
        return ok;
    }

    void closeCamera()
    {
        if (fd >= 0 && streaming)
        {
            v4l2_buf_type type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
            xioctl(fd, VIDIOC_STREAMOFF, &type);
            streaming = false;
        }
        for (auto &buffer : buffers)
        {
            if (buffer.start && buffer.start != MAP_FAILED)
                munmap(buffer.start, buffer.length);
            buffer.start = nullptr;
            buffer.length = 0;
        }
        buffers.clear();
        if (fd >= 0)
        {
            close(fd);
            fd = -1;
        }
    }

private:
    int fd = -1;
    bool streaming = false;
    uint32_t pixelFormat = 0;
    vector<Buffer> buffers;

    void setControl(uint32_t id, int32_t value)
    {
        if (fd < 0)
            return;
        v4l2_control ctrl{};
        ctrl.id = id;
        ctrl.value = value;
        xioctl(fd, VIDIOC_S_CTRL, &ctrl); // 일부 카메라/노드에서 실패 가능: 치명 오류로 보지 않음
    }

    static string fourccName(uint32_t f)
    {
        string s(4, ' ');
        s[0] = static_cast<char>(f & 0xff);
        s[1] = static_cast<char>((f >> 8) & 0xff);
        s[2] = static_cast<char>((f >> 16) & 0xff);
        s[3] = static_cast<char>((f >> 24) & 0xff);
        return s;
    }
};

static void captureLoop(V4L2Camera *cam, atomic<bool> *running)
{
    if (!cam->openCamera())
    {
        cerr << cam->label << " " << cam->device << " error: " << cam->error << endl;
        return;
    }

    Mat frame;
    double lastTick = static_cast<double>(getTickCount());
    double smoothFps = 0.0;
    while (running->load())
    {
        if (!cam->readFrame(frame))
            continue;

        const double now = static_cast<double>(getTickCount());
        const double currentFps = getTickFrequency() / (now - lastTick);
        lastTick = now;
        smoothFps = (smoothFps <= 0.0) ? currentFps : 0.90 * smoothFps + 0.10 * currentFps;
        cam->fps = smoothFps;

        {
            lock_guard<mutex> lock(cam->frameMutex);
            frame.copyTo(cam->latestFrame);
        }
        cam->firstFrame = true;
    }
    cam->closeCamera();
}

static Mat displayFrame(V4L2Camera &cam)
{
    Mat frame;
    {
        lock_guard<mutex> lock(cam.frameMutex);
        if (!cam.latestFrame.empty())
            cam.latestFrame.copyTo(frame);
    }
    if (frame.empty())
    {
        frame = Mat::zeros(max(120, cam.height), max(240, cam.width), CV_8UC3);
        string msg = cam.failed ? cam.error : (cam.opened ? "waiting frame" : "opening");
        putText(frame, msg, Point(20, frame.rows / 2), FONT_HERSHEY_SIMPLEX, 0.7, Scalar(0, 0, 255), 2);
    }

    putText(frame, cam.label, Point(20, 30), FONT_HERSHEY_SIMPLEX, 0.8, Scalar(0, 255, 255), 2);
    putText(frame, cam.device, Point(20, 60), FONT_HERSHEY_SIMPLEX, 0.6, Scalar(255, 255, 255), 2);
    putText(frame, format("input fps %.1f / %d", cam.fps.load(), cam.fpsTarget), Point(20, 90), FONT_HERSHEY_SIMPLEX, 0.6, Scalar(0, 255, 0), 2);
    return frame;
}

int main(int argc, char **argv)
{
    const string dev1 = (argc >= 2) ? argv[1] : getenvString("CAM1", "/dev/video0");
    const string dev2 = (argc >= 3) ? argv[2] : getenvString("CAM2", "/dev/video2");
    const int width = getenvInt("CAM_WIDTH", 320);
    const int height = getenvInt("CAM_HEIGHT", 180);
    const int fps = getenvInt("CAM_FPS", 30);
    const bool useYuyv = getenvInt("USE_YUYV", 0) == 1;

    setNumThreads(1);

    V4L2Camera cam1("57-1 C920", dev1, width, height, fps, useYuyv);
    V4L2Camera cam2("57-2 C920", dev2, width, height, fps, useYuyv);

    cout << "57_two_camera: V4L2 mmap dual C920 video I/O test, no DNN analysis" << endl;
    cout << "  cam1=" << dev1 << " cam2=" << dev2 << endl;
    cout << "  request=" << width << "x" << height << "@" << fps
         << " fourcc=" << (useYuyv ? "YUYV" : "MJPG") << endl;
    cout << "  exposure: CAM_AUTO_EXPOSURE=0 manual, CAM_EXPOSURE=" << getenvInt("CAM_EXPOSURE", 120)
         << ", CAM_GAIN=" << getenvInt("CAM_GAIN", 80) << endl;
    cout << "  quit: ESC or q" << endl;

    atomic<bool> running{true};
    thread t1(captureLoop, &cam1, &running);
    thread t2(captureLoop, &cam2, &running);

    namedWindow("57-1 C920", WINDOW_NORMAL);
    namedWindow("57-2 C920", WINDOW_NORMAL);

    auto nextDisplay = chrono::steady_clock::now();
    auto nextLog = chrono::steady_clock::now() + chrono::seconds(1);
    while (true)
    {
        imshow("57-1 C920", displayFrame(cam1));
        imshow("57-2 C920", displayFrame(cam2));

        const auto now = chrono::steady_clock::now();
        if (now >= nextLog)
        {
            cout << "fps cam1=" << cam1.fps.load()
                 << " cam2=" << cam2.fps.load()
                 << " firstFrame cam1=" << cam1.firstFrame.load()
                 << " cam2=" << cam2.firstFrame.load() << endl;
            nextLog = now + chrono::seconds(1);
        }

        const char key = static_cast<char>(waitKey(1));
        if (key == 27 || key == 'q' || key == 'Q')
            break;

        nextDisplay += chrono::milliseconds(1000 / max(1, fps));
        this_thread::sleep_until(nextDisplay);
        if (chrono::steady_clock::now() > nextDisplay + chrono::seconds(1))
            nextDisplay = chrono::steady_clock::now();
    }

    running = false;
    if (t1.joinable()) t1.join();
    if (t2.joinable()) t2.join();
    destroyAllWindows();
    return 0;
}
