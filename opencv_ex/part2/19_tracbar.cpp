#include "colors.hpp"
#include <iostream>
#include <opencv2/opencv.hpp>

using namespace std;
using namespace cv;


void on_level_change(int pos, void* data); 


int main()
{
    int pos = 0; // 트랙바의 위치를 저장할 변수
    
    String folderPath = "/home/korea_hrd_1_12/hrd/opencv_ex/data/";
    Mat img = imread(folderPath + "lenna.bmp");
    namedWindow("img");
    createTrackbar("level", "img", &pos, 255, on_level_change, (void*)&img); // "img" 창에 트랙바 생성


    while (true)
    {
        imshow("img", img);
        if (waitKey(30) == 27) // ESC 키 입력 시 종료
            break;
    }
    destroyAllWindows();
    return 0;
}

void on_level_change(int pos, void* data) {
    Mat *img = (Mat*)data;
    cout <<  pos << endl;
    img -> setTo(Scalar(pos, 0, 0));
}
 

// 이 코드는 트랙바의 위치(pos)가 변경될 때마다 on_level_change 콜백 함수가 호출되어, 트랙바의 현재 위치 값을 콘솔에 출력하고, 
// 트랙바의 위치 값(pos)을 이미지에 더하는 역할을 합니다. 트랙바를 움직이면 이미지의 밝기가 변경되는 효과가 나타납니다.

//쉽게 말해 트랙바를 움직이면 on_level_change 함수가 호출되어 트랙바의 위치(pos)가 이미지에 더해지면서 이미지의 밝기가 조절되는 간단한 인터랙티브 프로그램입니다.
