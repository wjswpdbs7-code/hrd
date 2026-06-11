#include "colors.hpp"
#include <iostream>
#include <opencv2/opencv.hpp>

using namespace std;
using namespace cv;

int main()
{
    const String folderPath = "/home/korea_hrd_1_12/hrd/opencv_ex/data/";
    Mat img = imread(folderPath + "milkdrop.bmp", IMREAD_GRAYSCALE);
    Mat img2, img3, img4, img5;
    threshold(img, img2, 0, 255, THRESH_OTSU);
    erode(img2, img3, Mat(),Point(-1,-1),5);
    dilate(img2, img4, Mat());
    morphologyEx(img2, img5, MORPH_OPEN, Mat(), Point(-1, -1), 5);

    Mat labels;
    int cnt = connectedComponents(img4, labels);

    cout << "number of labels: " << cnt << endl;

    Mat stats, centroids;
    cnt = connectedComponentsWithStats(img4, labels, stats, centroids);

    for (int i = 1; i < cnt; i++) {
        int *p = stats.ptr<int>(i);
        if (p[4] > 20) {
            continue;
        }
        rectangle(img4, Rect(p[0], p[1], p[2], p[3]), Scalar(128));
        circle(img4, Point(centroids.ptr<int>(i)[0], centroids.ptr<int>(i)[1]), 5, Scalar(128), -1);
    }
    imshow("sudoku", img);
    imshow("thresh_binary", img2);
    imshow("erode", img3);
    imshow("dialate", img4);
    imshow("open", img5);
    waitKey();

    return 0;
}


//레이블링은 이미지에서 객체를 식별하고 각 객체에 고유한 레이블을 할당하는 과정입니다.
//이 코드는 이미지에서 객체를 식별하기 위해 이진화와 형태학적 연산을 사용하여 레이블링을 수행하는 예제입니다. 

//쉽게 말해 이미지에서 객체를 찾아내고 각 객체에 번호를 붙이는 작업입니다.


//코드에서는 먼저 이미지를 그레이스케일로 읽어온 후, Otsu의 이진화 방법을 사용하여 이진 이미지를 생성합니다.

//그 다음, 침식과 팽창 연산을 사용하여 객체의 경계를 다듬고, 형태학적 열림 연산을 사용하여 작은 노이즈를 제거합니다.

//마지막으로, connectedComponents 함수를 사용하여 레이블링을 수행하고, 각 객체의 통계 정보와 중심점을 계산하여 사각형과 원으로 표시합니다.
