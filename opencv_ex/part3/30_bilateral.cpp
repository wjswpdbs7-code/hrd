#include <iostream>
#include <opencv2/opencv.hpp>
#include <vector>

using namespace std;
using namespace cv;

int main()
{
    const String folderPath = "/home/korea_hrd_1_12/hrd/opencv_ex/data/";
    Mat img = imread(folderPath + "oioi_cat.jpg", IMREAD_GRAYSCALE);
    vector<Mat> images;
    images.push_back(img.clone());
    Mat noise(img.size(), CV_32SC1);
    randn(noise, 0, 15);
    add(img, noise, img, Mat(), CV_8U);
    images.push_back(img);
    images.emplace_back(Mat()); // 벡터 내부에 바로 생성.
    images.emplace_back(Mat());
    GaussianBlur(img, images[2], Size(), 5);
    bilateralFilter(img, images[3], -1, 10, 5);

    int i = 1;
    for (auto img : images)
    {
        imshow("img" + to_string(i), img);
        ++i;
    }

    waitKey();
    destroyAllWindows();
    return 0;
}

// 1,2,3,4의 이미지는 각각 원본, 노이즈 추가, 가우시안 블러, 양방향 필터링 결과입니다.
// 양방향 필터링이란 이미지의 가장자리(edge)를 보존하면서 노이즈를 제거하는 필터링 방법입니다. 
// 일반적인 블러링 필터는 이미지의 모든 픽셀을 평균화하여 노이즈를 제거하지만, 양방향 필터링은 픽셀의 공간적 거리와 색상 차이를 고려하여 필터링을 수행합니다. 
// 이로 인해 이미지의 가장자리가 흐려지지 않고 선명하게 유지됩니다.