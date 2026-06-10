#include <iostream>
#include <opencv2/opencv.hpp> // OpenCV 헤더 파일 포함
#include "colors.hpp" // colors.hpp 헤더 파일 포함


using namespace std;
using namespace cv;

String folderPath = "/home/korea_hrd_1_12/hrd/opencv_ex/data/";

int main()
{
    Mat img1 = imread(folderPath + "dog.bmp"); // 이미지 파일 읽기

    Mat img2 = img1;
    Mat img3;
    img3 = img1; 

    Mat img4 = img1.clone();
    Mat img5;
    img1.copyTo(img5);
    for(int i = 0; i <  10; i++){
        for(int j = 0; j < 10; j++){
            Vec3b &pixel = img5.at<Vec3b>(i, j); // img5의 (i, j) 위치에 있는 픽셀에 대한 참조를 가져옵니다. Vec3b는 3채널(예: BGR) 이미지에서 각 채널이 8비트 unsigned char인 픽셀을 나타내는 OpenCV의 데이터 타입입니다. pixel은 img5의 (i, j) 위치에 있는 픽셀을 참조하는 변수입니다.
            cout << pixel[0] << pixel[1] << pixel[2] << endl; // pixel의 각 채널 값을 출력합니다. pixel[0]은 Blue 채널, pixel[1]은 Green 채널, pixel[2]는 Red 채널을 나타냅니다. cout << pixel[0] << pixel[1] << pixel[2] << endl;은 (i, j) 위치에 있는 픽셀의 BGR 값을 콘솔에 출력하는 코드입니다.
            pixel[0] = 0; // Blue channel
            pixel[1] = 0; // Green channel
            pixel[2] = 0; // Red channel  
        }
    }
    img1.setTo(colors::YELLOW);
    Rect roi(220,120,200,200);

    Mat img6 = img4(roi);// 얕은복사 
    img6.setTo(colors::BLACK); 

    imshow("img1", img1); 
    imshow("img2", img2); 
    imshow("img3", img3); 
    imshow("img4", img4); 
    imshow("img5", img5); 
    imshow("img6", img6); 
    waitKey(); 
    destroyAllWindows(); 

    return 0;
}

// 코드의 진행 흐름

// 1. img1을 dog.bmp 이미지로 초기화합니다.
// 2. img2는 img1과 동일한 데이터를 참조하게 됩니다.
// 3. img3는 img1과 동일한 데이터를 참조하게 됩니다.
// 4. img4는 img1의 데이터를 완전히 복사하여 독립적인 이미지 데이터를 갖게 됩니다.
// 5. img5는 img1의 데이터를 완전히 복사하여 독립적인 이미지 데이터를 갖게 됩니다.
// 6. img1의 모든 픽셀 값을 노란색으로 설정합니다. 이 변경 사항은 img1, img2, img3에 영향을 미쳐 모두 노란색으로 보이게 됩니다. img4와 img5는 영향을 받지 않습니다.
// 7. roi로 지정된 관심 영역을 img6에 복사합니다. img6는 img4의 관심 영역에 해당하는 부분을 참조하게 됩니다.
// 8. img6의 모든 픽셀 값을 검은색으로 설정합니다. 이 변경 사항은 img6에 영향을 미쳐 검은색으로 보이게 됩니다. img2와 img3는 영향을 받지 않습니다. img4와 img5는 영향을 받지 않습니다.
// 9. img1, img2, img3, img4, img5, img6를 각각의 창에 표시합니다.
// 10. 키 입력을 대기하고, 모든 창을 닫습니다.

