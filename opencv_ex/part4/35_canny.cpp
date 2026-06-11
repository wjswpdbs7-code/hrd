#include <iostream>
#include <opencv2/opencv.hpp> 
// #include "colors.hpp" // 현재 코드에서 cam_w, cam_h 정의용으로 쓰인 것으로 추정

using namespace std;
using namespace cv;

String folderPath = "/home/korea_hrd_1_12/hrd/opencv_ex/data/";

// 가상의 카메라 크기 정의 (colors.hpp에 없다면 직접 정의 필요)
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
    // 리눅스 환경에서는 DIVX 대신 XVID 또는 MJPG가 더 잘 작동할 수 있습니다.
    int fourcc = VideoWriter::fourcc('X', 'V', 'I', 'D'); 
    
    // 파일 저장을 위해 outputVideo 초기화
    VideoWriter outputVideo(folderPath + "file_roi_input.avi", fourcc, fps, Size(cam_w, cam_h)); 
    if (!outputVideo.isOpened()) {
        cerr << "비디오 저장 파일 열기 실패!" << endl;
        return -1;
    }

    Mat frame, edge;
    // 트랙바 변수는 반드시 초기화가 되어 있어야 버그가 안 생깁니다.
    int low_th = 50;
    int high_th = 150;
    
    // 오타 수정: nameWindow -> namedWindow
    namedWindow("frame");
    createTrackbar("lowthreshold", "frame", &low_th, 255);
    createTrackbar("highthreshold", "frame", &high_th, 255);

    for (int i = 0; i < 10000; i++) { 
        cap >> frame; 
        if (frame.empty()) {
            cerr << "프레임 복사 실패!" << endl;
            break;
        }

        // 캐니 에지 검출 연산
        Canny(frame, edge, low_th, high_th);
        
        // 화면에 프레임 표시
        imshow("frame", frame);
        imshow("edge", edge); // 검출된 에지 화면도 함께 보기 위해 추가

        // 동영상 녹화 (현재 코드는 에지 영상이 아닌 원본 칼라 영상을 저장하도록 설정됨)
        outputVideo.write(frame); 

        if (waitKey(30) == 27) { // ESC 키 누르면 종료
            break; 
        }
    } // <-- 누락되었던 for 루프 닫는 괄호 추가

    cap.release(); 
    outputVideo.release(); 
    destroyAllWindows(); 

    return 0;
}
