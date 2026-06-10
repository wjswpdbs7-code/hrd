#include <iostream>
#include <opencv2/opencv.hpp> // OpenCV 헤더 파일 포함
#include "colors.hpp" // colors.hpp 헤더 파일 포함


using namespace std;
using namespace cv;

String folderPath = "/home/korea_hrd_1_12/hrd/opencv_ex/data/";

int main()
{
    VideoCapture cap(0, CAP_V4L2); // 기본 카메라(웹캠)를 열기 위한 VideoCapture 객체 생성 CAP_V4L2는 Linux에서 Video4Linux2 백엔드를 사용하여 카메라를 열도록 지정하는 플래그입니다. 이 플래그는 Linux 시스템에서 카메라를 사용할 때 권장되는 백엔드입니다.
    if (!cap.isOpened()) { // 카메라가 정상적으로 열렸는지 확인
        cerr << "카메라 열기 실패!" << endl; // 카메라를 열 수 없는 경우 에러 메시지 출력
        return -1; // 프로그램 종료
    }
    //mjpg는 압축된 영상 스트림을 제공하는 백엔드입니다. 이 백엔드는 카메라에서 MJPEG(Motion JPEG) 형식으로 압축된 영상을 읽어올 때 사용됩니다. 
    cap.set(CAP_PROP_FOURCC, VideoWriter::fourcc('M', 'J', 'P', 'G')); // 카메라에서 MJPEG 형식으로 영상을 읽어오도록 설정
    cap.set(CAP_PROP_FRAME_WIDTH, 640); // 카메라에서 읽어올 프레임의 너비를 640으로 설정
    cap.set(CAP_PROP_FRAME_HEIGHT, 480); // 카메라에서 읽어올 프레임의 높이를 480으로 설정
    cap.set(CAP_PROP_FPS, 30); // 카메라에서 읽어올 프레임의 초당 프레임 수를 30으로 설정
    Mat frame; // 프레임을 저장할 Mat 객체 생성
    for (int i = 0; i < 1000; i++) { // 1000 프레임 동안 반복
        cap >> frame; // 카메라에서 프레임을 읽어와 frame 변수에 저장
        if (waitKey(30) == 27) { // 30ms 동안 키 입력 대기, ESC 키(ASCII 코드 27)가 눌리면 루프 종료
            break; // 루프 종료
        }
        imshow("frame", frame); // 읽어온 프레임을 "frame" 창에 표시

    }
    cap.release(); // 카메라 자원 해제
    destroyAllWindows(); // 모든 OpenCV 창 닫기

    return 0;
}


