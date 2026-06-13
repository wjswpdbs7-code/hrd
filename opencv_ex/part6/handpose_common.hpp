#pragma once

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include <opencv2/core.hpp>
#include <opencv2/dnn.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/videoio.hpp>

namespace handpose_example {

static const int POSE_PAIRS[20][2] = {
    {0, 1}, {1, 2}, {2, 3}, {3, 4},      // thumb
    {0, 5}, {5, 6}, {6, 7}, {7, 8},      // index
    {0, 9}, {9, 10}, {10, 11}, {11, 12}, // middle
    {0, 13}, {13, 14}, {14, 15}, {15, 16}, // ring
    {0, 17}, {17, 18}, {18, 19}, {19, 20}  // small
};

inline bool fileExists(const std::string &path)
{
    std::ifstream file(path);
    return file.good();
}

inline int getenvInt(const char *name, int fallback)
{
    const char *value = std::getenv(name);
    if (!value || !*value)
        return fallback;
    try
    {
        return std::stoi(value);
    }
    catch (...)
    {
        return fallback;
    }
}

inline int roundDownToMultipleOf8(int value)
{
    return std::max(8, (value / 8) * 8);
}

inline cv::VideoCapture openCamera(const std::string &devicePath, int captureWidth, int captureHeight, int captureFps)
{
    const bool numericIndex = !devicePath.empty() && std::all_of(devicePath.begin(), devicePath.end(), ::isdigit);
    cv::VideoCapture cap;
    if (numericIndex)
        cap.open(std::stoi(devicePath), cv::CAP_V4L2);
    else
        cap.open(devicePath, cv::CAP_V4L2);
    if (!cap.isOpened())
        return cap;

    // Logitech C920은 MJPG에서 USB 대역폭을 덜 쓰므로 두 대 동시 실행에 유리하다.
    // WSL/usbip에서 MJPG가 불안정하면 HANDPOSE_USE_YUYV=1 로 낮은 해상도 YUYV를 강제한다.
    if (getenvInt("HANDPOSE_USE_YUYV", 0) == 1)
        cap.set(cv::CAP_PROP_FOURCC, cv::VideoWriter::fourcc('Y', 'U', 'Y', 'V'));
    else
        cap.set(cv::CAP_PROP_FOURCC, cv::VideoWriter::fourcc('M', 'J', 'P', 'G'));
    cap.set(cv::CAP_PROP_FRAME_WIDTH, captureWidth);
    cap.set(cv::CAP_PROP_FRAME_HEIGHT, captureHeight);
    cap.set(cv::CAP_PROP_FPS, captureFps);
    cap.set(cv::CAP_PROP_BUFFERSIZE, 1);

    return cap;
}

inline int runHandPose(const std::string &defaultDevicePath, const std::string &windowTitle, int argc, char **argv)
{
    const std::string folderPath = "/home/jjy_laptop/hrd/opencv_ex/data/";
    const std::string protoFile = folderPath + "pose_deploy.prototxt";
    const std::string weightsFile = folderPath + "pose_iter_102000.caffemodel";

    if (!fileExists(protoFile) || !fileExists(weightsFile))
    {
        std::cerr << "Missing model file:\n"
                  << "  " << protoFile << " exists=" << fileExists(protoFile) << '\n'
                  << "  " << weightsFile << " exists=" << fileExists(weightsFile) << std::endl;
        return 1;
    }

    const std::string devicePath = (argc >= 2) ? argv[1] : defaultDevicePath;

    // C920 + CPU DNN 기준 기본값. 필요하면 환경변수로 조정 가능.
    const int captureWidth = getenvInt("HANDPOSE_CAPTURE_WIDTH", 320);
    const int captureHeight = getenvInt("HANDPOSE_CAPTURE_HEIGHT", 180);
    const int captureFps = getenvInt("HANDPOSE_CAPTURE_FPS", 30);
    const int inputHeight = getenvInt("HANDPOSE_INPUT_HEIGHT", 128); // 기존 368보다 훨씬 빠름
    const int processEvery = std::max(1, getenvInt("HANDPOSE_PROCESS_EVERY", 1));
    const float thresh = 0.01f;
    const int nPoints = 22;

    // 두 프로세스를 동시에 실행할 때 CPU 스레드 과점유를 줄임.
    cv::setNumThreads(std::max(1, getenvInt("HANDPOSE_OPENCV_THREADS", 2)));

    std::cout << windowTitle << " opening camera " << devicePath << std::endl;

    cv::VideoCapture cap = openCamera(devicePath, captureWidth, captureHeight, captureFps);
    if (!cap.isOpened())
    {
        std::cerr << "Unable to connect to camera: " << devicePath << std::endl;
        return 1;
    }

    cv::Mat frame;
    cap >> frame;
    if (frame.empty())
    {
        std::cerr << "Camera opened but first frame is empty: " << devicePath << std::endl;
        return 1;
    }

    const int frameWidth = frame.cols;
    const int frameHeight = frame.rows;
    const float aspectRatio = frameWidth / static_cast<float>(frameHeight);
    const int inHeight = roundDownToMultipleOf8(inputHeight);
    const int inWidth = roundDownToMultipleOf8(static_cast<int>(aspectRatio * inHeight));

    std::cout << windowTitle << " device=" << devicePath
              << " capture=" << frameWidth << "x" << frameHeight << "@" << captureFps
              << " input=" << inWidth << "x" << inHeight
              << " processEvery=" << processEvery
              << " opencvThreads=" << cv::getNumThreads() << std::endl;

    cv::dnn::Net net = cv::dnn::readNetFromCaffe(protoFile, weightsFile);
    net.setPreferableBackend(cv::dnn::DNN_BACKEND_OPENCV);
    net.setPreferableTarget(cv::dnn::DNN_TARGET_CPU);

    cv::namedWindow(windowTitle, cv::WINDOW_NORMAL);

    std::vector<cv::Point> points(nPoints, cv::Point(-1, -1));
    int frameNo = 0;
    double lastTick = static_cast<double>(cv::getTickCount());
    double smoothedFps = 0.0;
    double lastInferenceMs = 0.0;

    while (true)
    {
        cap >> frame;
        if (frame.empty())
        {
            std::cerr << "Empty frame from camera: " << devicePath << std::endl;
            break;
        }

        const bool runInference = (frameNo % processEvery == 0);
        if (runInference)
        {
            const double inferStart = static_cast<double>(cv::getTickCount());
            cv::Mat inpBlob = cv::dnn::blobFromImage(frame, 1.0 / 255.0, cv::Size(inWidth, inHeight), cv::Scalar(0, 0, 0), false, false);
            net.setInput(inpBlob);
            cv::Mat output = net.forward();

            const int channels = output.size[1];
            const int H = output.size[2];
            const int W = output.size[3];
            const int usablePoints = std::min(nPoints, channels);
            std::fill(points.begin(), points.end(), cv::Point(-1, -1));

            for (int n = 0; n < usablePoints; n++)
            {
                // 기존 코드는 22개 heatmap을 매번 frame 크기로 resize해서 매우 느렸음.
                // 작은 heatmap에서 바로 max를 찾고 좌표만 frame 크기로 스케일링한다.
                cv::Mat probMap(H, W, CV_32F, output.ptr(0, n));
                cv::Point maxLoc;
                double prob = 0.0;
                cv::minMaxLoc(probMap, nullptr, &prob, nullptr, &maxLoc);

                if (prob > thresh)
                {
                    const int x = static_cast<int>((maxLoc.x * frameWidth) / static_cast<float>(W));
                    const int y = static_cast<int>((maxLoc.y * frameHeight) / static_cast<float>(H));
                    points[n] = cv::Point(x, y);
                }
            }

            lastInferenceMs = 1000.0 * (static_cast<double>(cv::getTickCount()) - inferStart) / cv::getTickFrequency();
        }

        for (const auto &pair : POSE_PAIRS)
        {
            const cv::Point &partA = points[pair[0]];
            const cv::Point &partB = points[pair[1]];
            if (partA.x < 0 || partA.y < 0 || partB.x < 0 || partB.y < 0)
                continue;

            cv::line(frame, partA, partB, cv::Scalar(0, 255, 255), 4);
            cv::circle(frame, partA, 5, cv::Scalar(0, 0, 255), -1);
            cv::circle(frame, partB, 5, cv::Scalar(0, 0, 255), -1);
        }

        const double now = static_cast<double>(cv::getTickCount());
        const double frameFps = cv::getTickFrequency() / (now - lastTick);
        lastTick = now;
        smoothedFps = (smoothedFps <= 0.0) ? frameFps : (0.90 * smoothedFps + 0.10 * frameFps);

        cv::putText(frame, windowTitle, cv::Point(20, 30), cv::FONT_HERSHEY_SIMPLEX, 0.75, cv::Scalar(0, 255, 255), 2);
        cv::putText(frame, cv::format("FPS %.1f  infer %.0f ms", smoothedFps, lastInferenceMs),
                    cv::Point(20, 60), cv::FONT_HERSHEY_SIMPLEX, 0.65, cv::Scalar(255, 50, 0), 2);
        cv::putText(frame, devicePath, cv::Point(20, 90), cv::FONT_HERSHEY_SIMPLEX, 0.60, cv::Scalar(255, 255, 255), 2);

        cv::imshow(windowTitle, frame);
        const char key = static_cast<char>(cv::waitKey(1));
        if (key == 27 || key == 'q' || key == 'Q')
            break;

        frameNo++;
    }

    cap.release();
    cv::destroyWindow(windowTitle);
    return 0;
}

} // namespace handpose_example
