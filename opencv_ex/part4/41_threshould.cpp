#include <iostream>
#include <opencv2/opencv.hpp>
#include <vector>

using namespace std;
using namespace cv;

int main()
{
    const String folderPath = "/home/korea_hrd_1_12/hrd/opencv_ex/data/";
    Mat img = imread(folderPath + "sudoku.jpg", IMREAD_GRAYSCALE);
    Mat img2;
    threshold(img, img2, 128, 255, THRESH_OTSU);
    adaptiveThreshold(img, img2, 255, ADAPTIVE_THRESH_MEAN_C, THRESH_BINARY, 35, 5);
    imshow("sudoku", img);
    imshow("threshold", img2);

    waitKey();
    destroyAllWindows();
    return 0;
}