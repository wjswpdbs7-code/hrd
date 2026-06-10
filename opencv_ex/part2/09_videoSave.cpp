#include <iostream>
#include <opencv2/opencv.hpp> 
#include "colors.hpp" 

using namespace std;
using namespace cv;

String folderPath = "/home/korea_hrd_1_12/hrd/opencv_ex/data/";

int main()
{
    VideoCapture cap(0, CAP_V4L2); 
    if (!cap.isOpened()) { 
        cerr << "카메라 열기 실패!" << endl; 
        return -1; 
    }
    
    int cam_w = 640;
    int cam_h = 480;
    cap.set(CAP_PROP_FOURCC, VideoWriter::fourcc('M', 'J', 'P', 'G')); 
    cap.set(CAP_PROP_FRAME_WIDTH, cam_w); 
    cap.set(CAP_PROP_FRAME_HEIGHT, cam_h); 
    cap.set(CAP_PROP_FPS, 30); 

    double fps = 30.0;
    int fourcc = VideoWriter::fourcc('D', 'I', 'V', 'X'); 
    VideoWriter outputVideo(folderPath + "file_roi_input.avi", fourcc, fps, Size(cam_w, cam_h)); 

    Mat frame; 

    // 사각형의 크기 지정
    int rect_size = 200;

    // 초기 위치 지정 (640x480 화면 안에서 무작위 또는 특정 위치 시작)
    int current_x = 100; 
    int current_y = 100; 

    // 이동 속도 및 방향 (X축으로 5픽셀, Y축으로 5픽셀씩 이동)
    // 숫자를 키우면 빨라지고, 줄이면 느려집니다.
    int dx = 5; 
    int dy = 5; 

    // 사각형 색상 초기화 (기본: RED)
    Scalar current_color = colors::RED;
    
    for (int i = 0; i < 10000; i++) { 
        cap >> frame; 
        if (frame.empty()) break; 
        
        flip(frame, frame, 1); 

        // 1. 다음 프레임에서의 위치 계산
        current_x += dx;
        current_y += dy;

        // 2. 벽 충돌 검사: 좌우 벽에 부딪혔을 때
        if (current_x <= 0) {
            current_x = 0;
            dx = -dx; // X축 방향 반전 (오른쪽으로)
            current_color = Scalar(rand() % 256, rand() % 256, rand() % 256); // 벽에 부딪히면 무작위 색상 변경
        }
        else if (current_x + rect_size >= frame.cols) {
            current_x = frame.cols - rect_size;
            dx = -dx; // X축 방향 반전 (왼쪽으로)
            current_color = Scalar(rand() % 256, rand() % 256, rand() % 256);
        }

        // 3. 벽 충돌 검사: 상하 벽에 부딪혔을 때
        if (current_y <= 0) {
            current_y = 0;
            dy = -dy; // Y축 방향 반전 (아래쪽으로)
            current_color = Scalar(rand() % 256, rand() % 256, rand() % 256);
        }
        else if (current_y + rect_size >= frame.rows) {
            current_y = frame.rows - rect_size;
            dy = -dy; // Y축 방향 반전 (위쪽으로)
            current_color = Scalar(rand() % 256, rand() % 256, rand() % 256);
        }

        // ROI 영역 추출 및 반전 (튕기는 처리를 먼저 해서 안전 영역 확보됨)
        Mat roi = frame(Rect(current_x, current_y, rect_size, rect_size)); 
        roi = ~roi; 

        // 화면에 사각형 표시 (충돌 시 바뀐 색상 적용)
        rectangle(frame, Rect(current_x, current_y, rect_size, rect_size), current_color, 2); 
        
        imshow("frame", frame); 
        if (waitKey(30) == 27) { 
            break; 
        }

        outputVideo << frame; 
    }
    cap.release(); 
    outputVideo.release(); 
    destroyAllWindows(); 

    return 0;
}
