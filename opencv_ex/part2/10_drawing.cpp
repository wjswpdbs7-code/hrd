#include <iostream>
#include <opencv2/opencv.hpp> 
#include "colors.hpp" 

using namespace std;
using namespace cv;

String folderPath = "/home/korea_hrd_1_12/hrd/opencv_ex/data/";

int main()
{

    Mat img(400, 600, CV_8UC3, colors::WHITE); // 400x600 크기의 흰색 배경 이미지 생성

    double a = 0; // 선의 끝 점의 x 좌표를 조절하는 변수
    double b = 0; // 선의 끝 점의 y 좌표를 조절
    double c = 0; 
    while (true) {
        Mat img2 = img.clone(); // 원본 이미지를 복제하여 작업할 이미지 생성

        line(img2, Point(50, 50), Point(200+a, 100+b), colors::BLUE, 3); // 파란색 선 그리기
        arrowedLine(img2, Point(50 + a, 100), Point(200,50), colors::ORANGE, 3, LINE_8); // 적색 화살표 그리기
        drawMarker(img2, Point(400 - a, 600 - b), colors::PURPLE, MARKER_CROSS); // 빨간색 십자 표시 그리기

        rectangle(img2, Point(300, 200), Point(350 + a, 250 + b), colors::GREEN, 3); // 녹색 사각형 그리기
        circle(img2, Point(500 - a, 300 + b), 50, colors::TEAL, 3); // 청록색 원 그리기
        // FILLED 대신 두께 '3'을 입력합니다.
        ellipse(img2, Point(200, 250), Size(60, 30), 20, 0, c, colors::MAGENTA, 3, LINE_AA);


       
        imshow("img", img2); // 생성한 이미지를 "img" 창에 표시
        if (waitKey(1000/30) == 27) break; // ESC 키 입력 시 종료
        a += 0.2; // 선의 끝 점의 x 좌표를 1씩 증가
        b += 0.5; // 선의 끝 점의 y 좌표를 2씩 증가
        c += 0.5; // 타원의 끝 각도를 1도씩 증가
    }
    destroyAllWindows(); 

    return 0;
}

//깊은 복사를 통해 원본 이미지를 유지하면서 선이 점점 길어지는 애니메이션 효과를 구현했습니다.
// 원본 이미지를 사용하는 경우에는 선이 면처럼 늘어나는 문제가 발생할

// 포인트나 크기를 소수점 단위로 올리는 경우 출력은 정수로 반올림되어 나타납니다. 따라서 선의 끝 점이 정수 좌표로 이동하면서 선이 점점 길어지는 효과가 나타납니다.

