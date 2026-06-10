#include "colors.hpp"
#include <iostream>
#include <opencv2/opencv.hpp>


using namespace std;
using namespace cv;

int main()
{
    const String folderPath = "/home/korea_hrd_1_12/hrd/opencv_ex/data/";
    double min, max;

    cout << "hello, world" << endl;
    Mat img = imread(folderPath + "lenna256.bmp", IMREAD_GRAYSCALE);
    Mat img2 = imread(folderPath + "square.bmp", IMREAD_GRAYSCALE);
    Mat dst1, dst2, dst3, dst4, dst5, dst6, dst7, dst8;

    bitwise_and(img, img2, dst1);
    bitwise_or(img, img2, dst2);
    bitwise_xor(img, img2, dst3);
    bitwise_not(img, dst4);
    add(img, img2, dst5);
    addWeighted(img, 0.9, img2, 0.1, 0, dst6);
    subtract(img, img2, dst7);
    absdiff(img, img2, dst8);
    
    vector<pair<String, Mat>> images = {
        {"and", dst1},
        {"or", dst2},
        {"xor", dst3},
        {"not", dst4},
        {"add", dst5},
        {"addWeighted", dst6},
        {"subtract", dst7},
        {"absdiff", dst8}
    };

    for (auto [name, image] : images) {
        imshow(name, image);
    }

    waitKey();

    return 0;
}

// 이 코드는 OpenCV 라이브러리를 사용하여 이미지의 비트 연산을 수행하는 예제입니다.

// 주요 기능:
// 1. 이미지를 불러와서 그레이스케일로 변환합니다.
// 2. 두 이미지에 대해 비트 AND, OR, XOR 연산을 수행합니다.
// 3. 한 이미지에 대해 비트 NOT 연산을 수행합니다.
// 4. 원본 이미지와 연산 결과 이미지를 화면에 표시합니다.

// 코드 설명:
// - `imread` 함수를 사용하여 이미지를 불러옵니다. `IMREAD_GRAYSCALE` 플래그를 사용하여 이미지를 그레이스케일로 변환합니다.
// - `bitwise_and`, `bitwise_or`, `bitwise_xor`, `bitwise_not` 함수를 사용하여 각각의 비트 연산을 수행합니다.
// - `imshow` 함수를 사용하여 원본 이미지와 연산 결과 이미지를 화면에 표시합니다.
// - `waitKey` 함수를 사용하여 키 입력을 기다립니다. 사용자가 키를 누르면 프로그램이 종료됩니다.

//연산 설명

// - 비트 AND: 두 이미지의 각 픽셀에 대해 AND 연산을 수행하여 결과를 생성합니다. 결과 픽셀은 두 입력 픽셀이 모두 255인 경우에만 255가 됩니다.
// - 비트 OR: 두 이미지의 각 픽셀에 대해 OR 연산을 수행하여 결과를 생성합니다. 결과 픽셀은 두 입력 픽셀 중 하나라도 255인 경우에 255가 됩니다.
// - 비트 XOR: 두 이미지의 각 �픽셀에 대해 XOR 연산을 수행하여 결과를 생성합니다. 결과 픽셀은 두 입력 픽셀이 서로 다를 때 255가 됩니다.
// - 비트 NOT: 한 이미지의 각 픽셀에 대해 NOT 연산을 수행하여 결과를 생성합니다. 결과 픽셀은 입력 픽셀이 255인 경우 0이 되고, 입력 픽셀이 0인 경우 255가 됩니다.