#include <opencv2/opencv.hpp>
#include <vector>

using namespace std;
using namespace cv;


int main()
{
    const String folderPath = "/home/korea_hrd_1_12/hrd/opencv_ex/data/";
    Mat img = imread(folderPath + "oioi_cat.jpg", IMREAD_GRAYSCALE);
    vector<Mat> images;

    Mat dx, dy;

    Sobel(img, dx, CV_32F, 1, 0);
    Sobel(img, dy, CV_32F, 0, 1);

    Mat magnitudeM, phaseM;
    magnitude(dx, dy, magnitudeM);
    phase(dx, dy, phaseM, true);

    dx.convertTo(dx, CV_8U);
    images.push_back(dx);
    dy.convertTo(dy, CV_8U);
    images.push_back(dy);
    magnitudeM.convertTo(magnitudeM, CV_8U);
    images.push_back(magnitudeM);
    phaseM.convertTo(phaseM, CV_8U);
    images.push_back(phaseM);
    Mat edge = magnitudeM > 150;
    images.push_back(edge);

    int i = 1;
    for (auto img : images)    {
        imshow("img" + to_string(i), img);
        ++i;
    }

    waitKey();
    destroyAllWindows();
    return 0;
}

// 각각의 점은 