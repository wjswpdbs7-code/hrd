#include "colors.hpp"
#include <iostream>
#include <opencv2/opencv.hpp>

using namespace std;
using namespace cv;

int main()
{
    const String folderPath = "/home/korea_hrd_1_12/hrd/opencv_ex/data/";
    // String name = "jun je yun";
    // int age =  18;
    // Point pt1(100, 200);
    // vector<float> scores = { 3.14, 6.66, 9.14 };
    // Mat mat1 = (Mat_<float>(2, 2) << 1.0f, 1.5f, 2.0f, 3.2f);
    
    String name;
    int age;
    Point pt1;
    vector<float> scores;
    Mat mat1;

    FileStorage fs;
    fs.open(folderPath + "mydata.yml", FileStorage::READ);
    fs["name"] >> name;
    fs["age"] >> age;
    fs["point"] >> pt1;
    fs["scores"] >> scores;
    fs["data"] >> mat1;

    cout << "Name: " << name << endl;
    cout << "Age: " << age << endl;
    cout << "Point: " << pt1 << endl;
    cout << "Scores: " << Mat(scores) << endl; // 벡터를 Mat으로 변환하여 출력 Mat(scores)로 출력하면 벡터의 요소들이 행렬 형태로 출력됩니다.
    cout << "Data:" << endl; 
    cout << mat1 << endl;

    fs.release();

    return 0;
}


// 이 코드는 트랙바의 위치(pos)가 변경될 때마다 on_level_change 콜백 함수가 호출되어, 트랙바의 현재 위치 값을 콘솔에 출력하고, 
// 트랙바의 위치 값(pos)을 이미지에 더하는 역할을 합니다. 트랙바를 움직이면 이미지의 밝기가 변경되는 효과가 나타납니다.

//쉽게 말해 트랙바를 움직이면 on_level_change 함수가 호출되어 트랙바의 위치(pos)가 이미지에 더해지면서 이미지의 밝기가 조절되는 간단한 인터랙티브 프로그램입니다.
