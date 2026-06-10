#include <iostream>
#include <opencv2/opencv.hpp> // OpenCV 헤더 파일 포함
#include <span>
#include <ranges>
#include "colors.hpp" // colors.hpp 헤더 파일 포함

using namespace std;
using namespace cv;

String folderPath = "/home/korea_hrd_1_12/hrd/opencv_ex/data/";

int main()
{
    Mat img1;
    Mat img2(100, 200, CV_8UC1);
    Mat img3(100, 200, CV_8UC3, colors::RED);
    Mat img4(Size(600, 800), CV_8UC3);

    // 외부 메모리 사용
    float data[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    Mat mat5(2, 5, CV_32FC1, data);

    // 동적 할당
    // vector<float> *data2
    auto data2 = make_unique<vector<float>>(10); // C++17의 std::make_unique를 사용하여 vector<float> 객체를 동적으로 할당합니다. 10은 벡터의 크기를 나타냅니다. 이제 data2는 10개의 float 요소를 가진 vector<float> 객체를 가리키게 됩니다.
    // for(int i = 0; i < 10; i++){
    //     data[i] = static_cast<float>(i + 1);
    // }
    for (auto& x : *data2) {
        x = 100; // C++17의 범위 기반 for 루프를 사용하여 data2 벡터의 각 요소에 100을 할당합니다. *data2는 data2가 가리키는 vector<float> 객체를 참조합니다. x는 벡터의 각 요소를 참조하는 변수입니다.
    }; // C++17의 범위 기반 for 루프와 std::span을 사용하여 data
    Mat mat6(2, 5, CV_32FC1, data2->data()); // Mat 객체 mat6을 생성합니다. 2는 행의 수, 5는 열의 수를 나타냅니다. CV_32FC1은 32비트 부동 소수점 단일 채널 형식을 나타냅니다. data2->data()는 data2가 가리키는 vector<float> 객체의 내부 배열에 대한 포인터를 반환합니다. 이제 mat6은 data2 벡터의 데이터를 사용하여 2x5 크기의 행렬로 초기화됩니다.

    cout << "mat5: " << mat5 << endl;
    cout << "mat6: " << mat6 << endl;

    // delete[] data2; // 동적 할당한 메모리 해제. 반드시 직접 해제 해야 함

    return 0;
}




