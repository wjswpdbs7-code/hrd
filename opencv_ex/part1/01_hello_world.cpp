#include <iostream>
#include <opencv2/opencv.hpp> // OpenCV 헤더 파일 포함
#include "colors.hpp" // colors.hpp 헤더 파일 포함


using namespace std;
using namespace cv;

String folderPath = "/home/korea_hrd_1_12/hrd/opencv_ex/data/";

int main()
{
    cout << "Hello, World!" << endl; 
    // Mat img = imread(folderPath + "oioi_cat.jpg"); // 이미지 파일 읽기
    // Mat img = Mat::zeros(480, 640, CV_8UC3); // 검은색 이미지 생성  Mat::zeros(높이, 너비, 데이터 타입)
    Mat img = Mat(480, 640, CV_8UC3, colors::YELLOW); // 빨간색 이미지 생성 
    Size size(640, 480); // 원하는 이미지 크기
    resize(img, img, size); // 이미지 크기 조정
    imshow("lenna", img); // 이미지 창에 이미지 표시
    waitKey(); // 키 입력 대기 현재는 아무 키나 누르면 창이 닫히도록 설정
    return 0;
}


