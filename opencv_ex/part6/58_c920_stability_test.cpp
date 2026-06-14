#include <algorithm>
#include <chrono>
#include <cerrno>
#include <cstring>
#include <filesystem>
#include <fcntl.h>
#include <iostream>
#include <linux/videodev2.h>
#include <numeric>
#include <string>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/select.h>
#include <unistd.h>
#include <vector>

#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>

using namespace std;
using namespace cv;
namespace fs = std::filesystem;

static int xioctl(int fd, unsigned long request, void *arg)
{
    int r;
    do { r = ioctl(fd, request, arg); } while (r == -1 && errno == EINTR);
    return r;
}

static int getenvInt(const char *name, int fallback)
{
    const char *v = getenv(name);
    if (!v || !*v) return fallback;
    try { return stoi(v); } catch (...) { return fallback; }
}

static string getenvString(const char *name, const string &fallback)
{
    const char *v = getenv(name);
    return (v && *v) ? string(v) : fallback;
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

struct Buffer { void *start = nullptr; size_t length = 0; };
struct Attempt { int width; int height; int fps; uint32_t fourcc; int exposure; int gain; };
struct Stats {
    bool opened = false;
    bool passed = false;
    string error;
    int frames = 0;
    int decodeFailures = 0;
    double avgFps = 0.0;
    double minMean = 0.0;
    double maxMean = 0.0;
    double avgStddev = 0.0;
    string imagePath;
};

class C920Capture
{
public:
    explicit C920Capture(string device_) : device(std::move(device_)) {}
    ~C920Capture() { closeAll(); }

    bool openAttempt(const Attempt &a, string &err)
    {
        attempt = a;
        fd = open(device.c_str(), O_RDWR | O_NONBLOCK, 0);
        if (fd < 0) { err = string("open failed: ") + strerror(errno); return false; }

        v4l2_capability cap{};
        if (xioctl(fd, VIDIOC_QUERYCAP, &cap) < 0) { err = string("QUERYCAP failed: ") + strerror(errno); return false; }
        if (!(cap.capabilities & V4L2_CAP_VIDEO_CAPTURE) || !(cap.capabilities & V4L2_CAP_STREAMING)) {
            err = "not a V4L2 streaming capture node";
            return false;
        }

        // 일부 C920/usbip 조합은 S_FMT/S_PARM/STREAMON 때 노출값이 되돌아가므로 각 단계 후 반복 적용한다.
        applyC920Controls();

        v4l2_format fmt{};
        fmt.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
        fmt.fmt.pix.width = a.width;
        fmt.fmt.pix.height = a.height;
        fmt.fmt.pix.pixelformat = a.fourcc;
        fmt.fmt.pix.field = V4L2_FIELD_NONE;
        if (xioctl(fd, VIDIOC_S_FMT, &fmt) < 0) { err = string("S_FMT failed: ") + strerror(errno); return false; }
        width = fmt.fmt.pix.width;
        height = fmt.fmt.pix.height;
        pixelFormat = fmt.fmt.pix.pixelformat;

        v4l2_streamparm parm{};
        parm.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
        parm.parm.capture.timeperframe.numerator = 1;
        parm.parm.capture.timeperframe.denominator = a.fps;
        xioctl(fd, VIDIOC_S_PARM, &parm);
        applyC920Controls();

        v4l2_requestbuffers req{};
        req.count = 6;
        req.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
        req.memory = V4L2_MEMORY_MMAP;
        if (xioctl(fd, VIDIOC_REQBUFS, &req) < 0 || req.count < 2) { err = string("REQBUFS failed: ") + strerror(errno); return false; }
        buffers.resize(req.count);
        for (size_t i = 0; i < buffers.size(); ++i) {
            v4l2_buffer buf{};
            buf.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
            buf.memory = V4L2_MEMORY_MMAP;
            buf.index = static_cast<uint32_t>(i);
            if (xioctl(fd, VIDIOC_QUERYBUF, &buf) < 0) { err = string("QUERYBUF failed: ") + strerror(errno); return false; }
            buffers[i].length = buf.length;
            buffers[i].start = mmap(nullptr, buf.length, PROT_READ | PROT_WRITE, MAP_SHARED, fd, buf.m.offset);
            if (buffers[i].start == MAP_FAILED) { err = string("mmap failed: ") + strerror(errno); return false; }
        }
        for (size_t i = 0; i < buffers.size(); ++i) {
            v4l2_buffer buf{};
            buf.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
            buf.memory = V4L2_MEMORY_MMAP;
            buf.index = static_cast<uint32_t>(i);
            if (xioctl(fd, VIDIOC_QBUF, &buf) < 0) { err = string("QBUF failed: ") + strerror(errno); return false; }
        }
        v4l2_buf_type type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
        if (xioctl(fd, VIDIOC_STREAMON, &type) < 0) { err = string("STREAMON failed: ") + strerror(errno); return false; }
        streaming = true;
        applyC920Controls();
        return true;
    }

    bool read(Mat &out, string &err)
    {
        // C920 over WSL/usbip can silently restore exposure_time_absolute to a
        // very slow value while streaming. Re-apply before every dequeue so a
        // single reset does not drop the camera back to 1~3 fps.
        applyC920Controls();

        fd_set fds;
        FD_ZERO(&fds);
        FD_SET(fd, &fds);
        timeval tv{};
        tv.tv_sec = 1;
        tv.tv_usec = 0;
        int r = select(fd + 1, &fds, nullptr, nullptr, &tv);
        if (r == 0) { err = "select timeout: camera produced no frame for 1s"; return false; }
        if (r < 0) { err = string("select failed: ") + strerror(errno); return false; }

        v4l2_buffer buf{};
        buf.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
        buf.memory = V4L2_MEMORY_MMAP;
        if (xioctl(fd, VIDIOC_DQBUF, &buf) < 0) {
            if (errno == EAGAIN) { err = "EAGAIN"; return false; }
            err = string("DQBUF failed: ") + strerror(errno);
            return false;
        }

        bool ok = false;
        if (pixelFormat == V4L2_PIX_FMT_MJPEG) {
            Mat raw(1, static_cast<int>(buf.bytesused), CV_8UC1, buffers[buf.index].start);
            out = imdecode(raw, IMREAD_COLOR);
            ok = !out.empty();
        } else if (pixelFormat == V4L2_PIX_FMT_YUYV) {
            Mat yuyv(height, width, CV_8UC2, buffers[buf.index].start);
            cvtColor(yuyv, out, COLOR_YUV2BGR_YUYV);
            ok = !out.empty();
        }

        if (xioctl(fd, VIDIOC_QBUF, &buf) < 0) {
            err = string("QBUF requeue failed: ") + strerror(errno);
            return false;
        }
        return ok;
    }

    void closeAll()
    {
        if (fd >= 0 && streaming) {
            v4l2_buf_type type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
            xioctl(fd, VIDIOC_STREAMOFF, &type);
            streaming = false;
        }
        for (auto &b : buffers) {
            if (b.start && b.start != MAP_FAILED) munmap(b.start, b.length);
        }
        buffers.clear();
        if (fd >= 0) { close(fd); fd = -1; }
    }

    int actualWidth() const { return width; }
    int actualHeight() const { return height; }
    uint32_t actualFourcc() const { return pixelFormat; }
    int configuredExposure() const { return getCtrl(V4L2_CID_EXPOSURE_ABSOLUTE, -1); }
    int configuredGain() const { return getCtrl(V4L2_CID_GAIN, -1); }

private:
    string device;
    int fd = -1;
    bool streaming = false;
    int width = 0;
    int height = 0;
    uint32_t pixelFormat = 0;
    Attempt attempt{};
    vector<Buffer> buffers;

    void setCtrl(uint32_t id, int32_t value)
    {
        if (fd < 0) return;
        v4l2_control c{};
        c.id = id;
        c.value = value;
        xioctl(fd, VIDIOC_S_CTRL, &c);
    }

    int getCtrl(uint32_t id, int fallback) const
    {
        if (fd < 0) return fallback;
        v4l2_control c{};
        c.id = id;
        if (xioctl(fd, VIDIOC_G_CTRL, &c) < 0) return fallback;
        return c.value;
    }

    void applyC920Controls()
    {
        setCtrl(V4L2_CID_EXPOSURE_AUTO_PRIORITY, 0);           // exposure_dynamic_framerate off
        setCtrl(V4L2_CID_EXPOSURE_AUTO, V4L2_EXPOSURE_MANUAL); // auto_exposure=1 manual
        setCtrl(V4L2_CID_EXPOSURE_ABSOLUTE, attempt.exposure);
        setCtrl(V4L2_CID_GAIN, attempt.gain);
        setCtrl(V4L2_CID_FOCUS_AUTO, 0);
        setCtrl(V4L2_CID_FOCUS_ABSOLUTE, getenvInt("CAM_FOCUS", 30));
        setCtrl(V4L2_CID_POWER_LINE_FREQUENCY, getenvInt("CAM_POWER_LINE", 2));
    }
};

static Stats runAttempt(const string &device, const Attempt &attempt, int seconds, const fs::path &outDir, int index)
{
    Stats s;
    C920Capture cap(device);
    string err;
    if (!cap.openAttempt(attempt, err)) {
        s.error = err;
        return s;
    }
    s.opened = true;
    cout << "attempt " << index << ": " << device << " actual=" << cap.actualWidth() << "x" << cap.actualHeight()
         << " fourcc=" << fourccName(cap.actualFourcc()) << " target=" << attempt.fps
         << " exposure=" << attempt.exposure << " gain=" << attempt.gain
         << " applied_exposure=" << cap.configuredExposure() << " applied_gain=" << cap.configuredGain() << endl;

    const auto deadline = chrono::steady_clock::now() + chrono::seconds(seconds);
    const auto start = chrono::steady_clock::now();
    vector<double> means;
    vector<double> stds;
    Mat best;
    int readMiss = 0;
    while (chrono::steady_clock::now() < deadline) {
        Mat frame;
        if (!cap.read(frame, err)) {
            if (err != "EAGAIN") ++readMiss;
            if (readMiss > 5 && s.frames == 0) { s.error = err; break; }
            continue;
        }
        if (frame.empty()) { ++s.decodeFailures; continue; }
        Scalar meanBgr, sdBgr;
        meanStdDev(frame, meanBgr, sdBgr);
        const double meanGray = (meanBgr[0] + meanBgr[1] + meanBgr[2]) / 3.0;
        const double stdGray = (sdBgr[0] + sdBgr[1] + sdBgr[2]) / 3.0;
        means.push_back(meanGray);
        stds.push_back(stdGray);
        if (best.empty() || stdGray > s.avgStddev) {
            frame.copyTo(best);
            s.avgStddev = stdGray;
        }
        ++s.frames;
    }
    const double elapsed = chrono::duration<double>(chrono::steady_clock::now() - start).count();
    s.avgFps = elapsed > 0.0 ? s.frames / elapsed : 0.0;
    if (!means.empty()) {
        auto [mn, mx] = minmax_element(means.begin(), means.end());
        s.minMean = *mn;
        s.maxMean = *mx;
        s.avgStddev = accumulate(stds.begin(), stds.end(), 0.0) / static_cast<double>(stds.size());
    }

    if (!best.empty()) {
        putText(best, format("C920 %.1f fps %dx%d %s", s.avgFps, cap.actualWidth(), cap.actualHeight(), fourccName(cap.actualFourcc()).c_str()),
                Point(15, 30), FONT_HERSHEY_SIMPLEX, 0.7, Scalar(0, 255, 0), 2);
        putText(best, format("frames=%d decode_fail=%d mean=%.1f..%.1f std=%.1f", s.frames, s.decodeFailures, s.minMean, s.maxMean, s.avgStddev),
                Point(15, 62), FONT_HERSHEY_SIMPLEX, 0.55, Scalar(0, 255, 255), 2);
        s.imagePath = (outDir / ("c920_attempt_" + to_string(index) + ".jpg")).string();
        imwrite(s.imagePath, best);
    }

    const bool enoughFrames = s.frames >= seconds * 20;
    const bool fpsOk = s.avgFps >= 20.0;
    const bool imageOk = !best.empty() && s.decodeFailures == 0 && s.avgStddev >= 2.0 && s.maxMean >= 3.0;
    s.passed = enoughFrames && fpsOk && imageOk;
    if (!s.passed && s.error.empty()) {
        s.error = format("not passed: fps=%.2f frames=%d decode_fail=%d image_std=%.2f mean_max=%.2f", s.avgFps, s.frames, s.decodeFailures, s.avgStddev, s.maxMean);
    }
    return s;
}

int main(int argc, char **argv)
{
    const string device = (argc >= 2) ? argv[1] : getenvString("CAM_DEVICE", "/dev/video0");
    const int seconds = getenvInt("TEST_SECONDS", 5);
    const fs::path outDir = getenvString("C920_OUT", "opencv_ex/part6/c920_test_output");
    fs::create_directories(outDir);
    setNumThreads(1);

    vector<Attempt> attempts;
    const int envW = getenvInt("CAM_WIDTH", 0);
    const int envH = getenvInt("CAM_HEIGHT", 0);
    const int envExp = getenvInt("CAM_EXPOSURE", 3);
    const int envGain = getenvInt("CAM_GAIN", 255);
    if (envW > 0 && envH > 0) {
        attempts.push_back({envW, envH, getenvInt("CAM_FPS", 30), V4L2_PIX_FMT_MJPEG, envExp, envGain});
        attempts.push_back({envW, envH, getenvInt("CAM_FPS", 30), V4L2_PIX_FMT_YUYV, envExp, envGain});
    } else {
        attempts = {
            {640, 480, 30, V4L2_PIX_FMT_MJPEG, envExp, envGain},
            {320, 180, 30, V4L2_PIX_FMT_MJPEG, envExp, envGain},
            {160, 90, 30, V4L2_PIX_FMT_MJPEG, envExp, envGain},
            {320, 180, 30, V4L2_PIX_FMT_YUYV, envExp, envGain},
            {640, 480, 30, V4L2_PIX_FMT_MJPEG, max(3, envExp * 2), envGain},
            {320, 180, 30, V4L2_PIX_FMT_MJPEG, max(3, envExp * 2), envGain}
        };
    }

    cout << "58_c920_stability_test: Logitech C920 WSL/V4L2 headless stability test" << endl;
    cout << "  device=" << device << " duration_per_attempt=" << seconds << "s output=" << fs::absolute(outDir) << endl;
    cout << "  pass condition: >=20 fps, >=20 valid frames/sec, no decode failure, non-empty saved image" << endl;

    Stats best;
    int i = 1;
    for (const auto &a : attempts) {
        Stats s = runAttempt(device, a, seconds, outDir, i);
        cout << "result " << i << ": " << (s.passed ? "PASS" : "FAIL") << " fps=" << s.avgFps << " frames=" << s.frames
             << " decode_fail=" << s.decodeFailures << " image=" << (s.imagePath.empty() ? "<none>" : s.imagePath)
             << " reason=" << s.error << endl;
        if (s.avgFps > best.avgFps) best = s;
        if (s.passed) {
            cout << "FINAL PASS: saved normal frame " << s.imagePath << endl;
            return 0;
        }
        ++i;
    }

    cerr << "FINAL FAIL: best fps=" << best.avgFps << " frames=" << best.frames << " image=" << best.imagePath << endl;
    cerr << "WSL/V4L2 camera is opened but the transport is not delivering 20fps. Check usbip reconnect/port and lighting; code saved the best diagnostic frame if any." << endl;
    return 2;
}
