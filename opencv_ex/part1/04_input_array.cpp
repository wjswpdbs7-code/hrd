#include <iostream>
#include <opencv2/opencv.hpp> // OpenCV 헤더 파일 포함
#include "colors.hpp" // colors.hpp 헤더 파일 포함


using namespace std;
using namespace cv;

String folderPath = "/home/korea_hrd_1_12/hrd/opencv_ex/data/";

void printMat(InputArray _mat, OutputArray _output);

int main()
{
    Mat img = Mat(10, 20, CV_8UC1, Scalar(125)); // 10x20 크기의 단일 채널 이미지 생성, 모든 픽셀 값을 125로 초기화합니다. CV_8UC1은 8비트 unsigned char 타입의 단일 채널 이미지를 나타냅니다. Scalar(125)는 모든 픽셀 값을 125로 설정하는 역할을 합니다.

    Mat mat2;
    printMat(img, mat2);
    cout << mat2 << endl; // mat2 행렬의 내용을 출력합니다. printMat() 함수는 img 행렬을 mat2로 복사하는 역할을 합니다. 따라서 mat2는 img와 동일한 크기와 데이터 타입을 가지며, 모든 픽셀 값이 125로 설정된 10x20 크기의 단일 채널 이미지가 됩니다. cout << mat2 << endl;은 mat2 행렬의 내용을 콘솔에 출력하는 코드입니다.
    return 0;
}


void printMat(InputArray _mat, OutputArray _output){
    Mat img = _mat.getMat(); 
    cout << img << endl; // img 행렬의 내용을 출력합니다. _mat.getMat()은 InputArray 객체에서 Mat 객체를 가져오는 역할을 합니다. 따라서 img는 _mat이 참조하는 Mat 객체를 가리키게 됩니다. cout << img << endl;은 img 행렬의 내용을 콘솔에 출력하는 코드입니다.
    Mat img2 = img + 3;
    img2.copyTo(_output); // img2 행렬의 내용을 _output으로 복사합니다. img2는 img 행렬의 각 요소에 3을 더한 새로운 Mat 객체입니다. copyTo() 함수는 img2의 내용을 _output이 참조하는 Mat 객체로 복사하는 역할을 합니다. 따라서 _output은 img2와 동일한 크기와 데이터 타입을 가지며, 각 픽셀 값이 img의 픽셀 값에 3이 더해진 이미지가 됩니다. 
}

