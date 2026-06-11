# include <opencv2/opencv.hpp>
#include <vector>

using namespace std;
using namespace cv;





int main(){

    const String folderPath = "/home/korea_hrd_1_12/hrd/opencv_ex/data/";
    Mat img = imread(folderPath + "candies.png");
    vector<Mat> bgr_planes;
    Mat b_planes, g_planes, r_planes;
    Mat empty(img.size(), CV_8UC1, Scalar(0));

    
    split(img, bgr_planes);
    merge(vector<Mat>({bgr_planes[0], empty, empty}), b_planes);
    merge(vector<Mat>({empty, bgr_planes[1], empty}), g_planes);
    merge(vector<Mat>({empty, empty, bgr_planes[2]}), r_planes);
    imshow("candies", img);
    imshow("b_plane", b_planes);
    imshow("g_plane", g_planes);
    imshow("r_plane", r_planes);
    waitKey();
    return 0;
}

// 이 코드는 이미지를 BGR 채널로 분리하여 각각의 채널을 별도의 이미지로 보여주는 코드입니다.
// split 함수를 사용하여 이미지를 BGR 채널로 분리한 후, merge 함수를 사용하여 각 채널을 다른 채널이 모두 0인 이미지로 합쳐서 보여줍니다. 
// 예를 들어, b_planes 이미지는 원본 이미지의 B 채널을 유지하고 G와 R 채널은 모두 0으로 설정된 이미지입니다. g_planes는 G 채널을 유지하고 B와 R 채널은 0으로 설정된 이미지이며, 
//r_planes는 R 채널을 유지하고 B와 G 채널은 0으로 설정된 이미지입니다.

// 이러한 기능을 써야히는 예시: 이미지에서 특정 색상 채널을 강조하거나 분석할 때, 또는 이미지 처리 작업에서 각 채널을 개별적으로 조작해야 할 때 유용합니다.( 예: 색상 보정, 채널별 필터링 등)

//이렇게 색상별로 접근하거나 조작할 하는것이 가능해집니다.