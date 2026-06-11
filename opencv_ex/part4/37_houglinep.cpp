#include <iostream>
#include <opencv2/opencv.hpp> 

using namespace std;
using namespace cv;

String folderPath = "/home/korea_hrd_1_12/hrd/opencv_ex/data/";

const int cam_w = 640;
const int cam_h = 480;

int main()
{
    VideoCapture cap(0, CAP_V4L2); 
    if (!cap.isOpened()) { 
        cerr << "카메라 열기 실패!" << endl; 
        return -1; 
    }

    cap.set(CAP_PROP_FOURCC, VideoWriter::fourcc('M', 'J', 'P', 'G')); 
    cap.set(CAP_PROP_FRAME_WIDTH, cam_w); 
    cap.set(CAP_PROP_FRAME_HEIGHT, cam_h); 
    cap.set(CAP_PROP_FPS, 30); 

    double fps = 30.0;
    int fourcc = VideoWriter::fourcc('X', 'V', 'I', 'D'); 
    
    VideoWriter outputVideo(folderPath + "file_roi_input.avi", fourcc, fps, Size(cam_w, cam_h)); 
    if (!outputVideo.isOpened()) {
        cerr << "비디오 저장 파일 열기 실패!" << endl;
        return -1;
    }

    Mat frame, edge;
    int low_th = 50;
    int high_th = 150;
    int h_thresh = 40; // 기준을 살짝 낮춰 선이 더 잘 끊겨 나오도록 유도

    // 📉 조정: 선의 길이를 줄이기 위해 최소 길이를 20픽셀로 대폭 감소
    int minLineLength = 20; 
    int maxLineGap = 5;     // 선이 쉽게 끊어지도록 허용 간격도 축소

    namedWindow("frame");
    createTrackbar("lowthreshold", "frame", &low_th, 255);
    createTrackbar("highthreshold", "frame", &high_th, 255);
    createTrackbar("hough_thresh", "frame", &h_thresh, 255); 
    createTrackbar("min_len", "frame", &minLineLength, 200);
    createTrackbar("max_gap", "frame", &maxLineGap, 100);

    vector<Vec4i> lines; 

    for (int i = 0; i < 10000; i++) { 
        cap >> frame; 
        if (frame.empty()) {
            cerr << "프레임 복사 실패!" << endl;
            break;
        }

        Canny(frame, edge, low_th, high_th);
        
        int actual_thresh = (h_thresh == 0) ? 1 : h_thresh;

        HoughLinesP(edge, lines, 1, CV_PI / 180, actual_thresh, minLineLength, maxLineGap);

        // ✅ 수정: C++ 방식으로 선의 개수를 최대 20개로 제한 (벡터 크기 축소)
        if (lines.size() > 20) {
            lines.resize(20);
        }

        for (auto l : lines) {
            line(frame, Point(l[0], l[1]), Point(l[2], l[3]), Scalar(0, 0, 255), 2); 
        }

        outputVideo.write(frame);

        imshow("frame", frame);
        imshow("edge", edge); 
        
        if (waitKey(30) == 27) { 
            break; 
        }
    } 

    cap.release(); 
    outputVideo.release(); 
    destroyAllWindows(); 

    return 0;
}
