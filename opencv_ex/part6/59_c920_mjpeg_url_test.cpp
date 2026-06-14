#include <chrono>
#include <filesystem>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>

#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/videoio.hpp>

using namespace std;
using namespace cv;
namespace fs = std::filesystem;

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

int main(int argc, char **argv)
{
    const string source = argc >= 2 ? argv[1] : getenvString("C920_URL", "http://127.0.0.1:8090/feed.mjpg");
    const int seconds = getenvInt("TEST_SECONDS", 5);
    const fs::path outDir = getenvString("C920_OUT", "/home/jjy_laptop/hrd/opencv_ex/part6/c920_test_output");
    fs::create_directories(outDir);

    cout << "59_c920_mjpeg_url_test: OpenCV URL/MJPEG C920 test" << endl;
    cout << "  source=" << source << " duration=" << seconds << "s output=" << outDir << endl;
    cout << "  pass condition: >=20 fps, >=20 valid frames/sec, non-empty saved image" << endl;

    VideoCapture cap(source, CAP_FFMPEG);
    if (!cap.isOpened()) {
        cerr << "FINAL FAIL: cannot open source. If using Windows bridge, detach C920 from WSL and keep start_c920_windows_bridge.ps1 running." << endl;
        return 2;
    }

    const auto deadline = chrono::steady_clock::now() + chrono::seconds(seconds);
    const auto start = chrono::steady_clock::now();
    int frames = 0;
    int empty = 0;
    vector<double> means;
    vector<double> stds;
    Mat best;
    double bestStd = -1.0;

    while (chrono::steady_clock::now() < deadline) {
        Mat frame;
        if (!cap.read(frame) || frame.empty()) {
            ++empty;
            continue;
        }
        Scalar meanBgr, sdBgr;
        meanStdDev(frame, meanBgr, sdBgr);
        const double meanGray = (meanBgr[0] + meanBgr[1] + meanBgr[2]) / 3.0;
        const double stdGray = (sdBgr[0] + sdBgr[1] + sdBgr[2]) / 3.0;
        means.push_back(meanGray);
        stds.push_back(stdGray);
        if (stdGray > bestStd) {
            bestStd = stdGray;
            frame.copyTo(best);
        }
        ++frames;
    }

    const double elapsed = chrono::duration<double>(chrono::steady_clock::now() - start).count();
    const double fps = elapsed > 0 ? frames / elapsed : 0.0;
    double minMean = 0.0, maxMean = 0.0, avgStd = 0.0;
    if (!means.empty()) {
        auto [mn, mx] = minmax_element(means.begin(), means.end());
        minMean = *mn;
        maxMean = *mx;
        avgStd = accumulate(stds.begin(), stds.end(), 0.0) / static_cast<double>(stds.size());
    }

    string imagePath;
    if (!best.empty()) {
        putText(best, format("C920 URL %.1f fps", fps), Point(15, 30), FONT_HERSHEY_SIMPLEX, 0.7, Scalar(0, 255, 0), 2);
        putText(best, format("frames=%d empty=%d mean=%.1f..%.1f std=%.1f", frames, empty, minMean, maxMean, avgStd), Point(15, 62), FONT_HERSHEY_SIMPLEX, 0.55, Scalar(0, 255, 255), 2);
        imagePath = (outDir / "c920_windows_bridge_test.jpg").string();
        imwrite(imagePath, best);
    }

    const bool pass = fps >= 20.0 && frames >= seconds * 20 && !best.empty() && avgStd >= 2.0 && maxMean >= 3.0;
    cout << "result: " << (pass ? "PASS" : "FAIL") << " fps=" << fps << " frames=" << frames << " empty=" << empty << " image=" << (imagePath.empty() ? "<none>" : imagePath) << endl;
    if (pass) {
        cout << "FINAL PASS: saved normal frame " << imagePath << endl;
        return 0;
    }
    cerr << "FINAL FAIL: URL/MJPEG source did not reach 20fps or did not produce a valid image." << endl;
    return 2;
}
