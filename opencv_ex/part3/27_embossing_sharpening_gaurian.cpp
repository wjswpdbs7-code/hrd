#include <iostream>
#include <opencv2/opencv.hpp>
#include "colors.hpp"

using namespace std;
using namespace cv;

String folderPath = "/home/korea_hrd_1_12/hrd/opencv_ex/data/";

void blur_ex(Mat &img);

int main()
{
    VideoCapture cap(0, CAP_V4L2);
    if (!cap.isOpened()) {
        cerr << "카메라 열기 실패!" << endl;
        return -1;
    }

    cap.set(CAP_PROP_FOURCC, VideoWriter::fourcc('M', 'J', 'P', 'G'));
    cap.set(CAP_PROP_FRAME_WIDTH, 640);
    cap.set(CAP_PROP_FRAME_HEIGHT, 480);
    cap.set(CAP_PROP_FPS, 30);
    
    int pos = 1;
    namedWindow("frame");
    // 트랙바 기본값을 1로 설정하여 초기 화면 멈춤 방지
    createTrackbar("alpha", "frame", &pos, 30);

    Mat frame;
    Mat blurM, dst; // 블러 이미지(blurM)와 결과 이미지(dst)

    for (int i = 0; i < 1000; i++) {
        cap >> frame;
        if (frame.empty()) break; // 프레임을 제대로 못 읽었을 때 예외 처리

        // 1. 원본 frame을 보존하면서 가우시안 블러 결과를 blurM에 저장
        // pos가 0일 때 에러 방지를 위해 가우시안 시그마 값을 pos + 0.1 로 설정
        GaussianBlur(frame, blurM, Size(0, 0), double(pos) + 0.1);

        // 2. 샤프닝 수식 적용 (트랙바 pos 값에 비례하여 선명도 조절)
        // 수식: 원본 + pos * (원본 - 블러) -> (1 + pos) * 원본 - pos * 블러
        dst = (1 + (float)pos * 0.1) * frame - ((float)pos * 0.1) * blurM;

        imshow("frame", dst);

        // 3. 키 입력 대기는 화면 출력(imshow) 이후에 배치하는 것이 좋습니다.
        if (waitKey(30) == 27) { 
            break;
        }
    }
    cap.release();
    destroyAllWindows();

    return 0;
}

void blur_ex(Mat &img)
{
    float data[] = {1, 1, 1, 1, 1, 1, 1, 1, 1};
    Mat blur(3, 3, CV_32F, data);
    blur = blur / 9;
    filter2D(img, img, -1, blur, Point(-1, -1), 0, BORDER_REPLICATE);
}
