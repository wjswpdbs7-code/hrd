#include <iostream>
#include <opencv2/opencv.hpp> // OpenCV 헤더 파일 포함

using namespace std;
using namespace cv;

String folderPath = "/home/korea_hrd_1_12/hrd/opencv_ex/data/";
// std::string folderPath; 

int main()
{
    Point_ <int> p1(1, 4);
    Point_ <float> p2(3.14, 4.31);
    Point_ <int> p3(5, 8);


    cout << "p1: " << p1 << endl;
    cout << "p2: " << p2 << endl; 
    cout << "p1 + p3: " << p1 + p3 << endl;

    Point p4(1, 2); // Point는 Point_<int>의 typedef입니다.
    Point2i p5(3, 4); // Point_<int>로 정의된 또 다른 타입입니다.
    Point2f p6(3.11, 2.11); // Point_<float>로 정의된 2D 포인트입니다.
    Point3f p7(1.0f, 2.0f, 3.0f); // Point_<float>로 정의된 3D 포인트입니다.

    cout << p4 << p5 << p6 << p7 << endl;

    Size sz1; //sz1이라는 Size 객체를 생성합니다. 이 객체는 너비와 높이를 나타내는 멤버 변수를 가지고 있습니다.
    Size2i sz2(10, 20); // sz2라는 Size2i 객체를 생성하고, 너비를 10, 높이를 20으로 초기화합니다. Size2i는 Size_<int>의 typedef입니다.
    sz1.width = 10; //private 변수가 아니므로 직접 접근하여 값을 설정할 수 있습니다.
    sz1.height = 20; // sz1의 높이 멤버 변수에 20을 할당합니다. 이제 sz1은 너비가 10이고 높이가 20인 크기를 나타냅니다.

    Size2f sz3(3.14, 6.78);
    cout << "sz1.area(): " << sz1.area() << "sz1.aspectRatio(): " << sz1.aspectRatio() << endl; 

    Rect rc1;
    Rect rc2(10, 10, 20, 20); // 각각 x, y, width, height를 나타냅니다. 
    Rect rc3 = rc1 + Size(50, 40);
    Rect rc4 = rc2 + Point(10, 10);
    Rect rc5 = rc3 & rc4; // rc3와 rc4의 교집합을 계산하여 rc5에 저장합니다. & 연산자는 두 사각형이 겹치는 부분을 나타내는 새로운 사각형을 반환합니다.
    Rect rc6 = rc3 | rc4; // rc3와 rc4의 합집합을 계산하여 rc6에 저장합니다. | 연산자는 두 사각형을 모두 포함하는 최소한의 사각형을 반환합니다.

    cout << "rc3: " << rc3 << endl;
    cout << "rc4: " << rc4 << endl;
    cout << "rc5: " << rc5 << endl;
    cout << "rc6: " << rc6 << endl;
    cout << rc6.contains(p1); // rc6 사각형이 p1 포인트를 포함하는지 여부를 확인합니다. contains() 함수는 p1이 rc6의 내부에 위치하는지 검사하여 true 또는 false를 반환합니다.

    Mat img = Mat::zeros(Size(100, 100), CV_8UC3); // 100x100 크기의 검은색 이미지 생성 CV_8UC3는 8비트 unsigned char 타입의 3채널 이미지를 나타냅니다. 즉, 각 픽셀은 빨강, 초록, 파랑 채널을 가지며, 초기값은 모두 0으로 설정되어 검은색이 됩니다.
    rectangle(img, rc3, (255, 255, 255)); // img 이미지에 rc3 사각형을 그립니다. (255, 255, 255)은 흰색을 나타내며, 사각형의 테두리가 흰색으로 그려집니다. rectangle() 함수는 img 이미지에 rc3 사각형을 그리는 역할을 합니다.
    rectangle(img, rc4, (255, 255, 255));
    rectangle(img, rc5, (255, 0, 0)); // rc5 사각형을 img 이미지에 그립니다. (255, 0, 0)은 빨간색을 나타내며, rc5 사각형의 테두리가 빨간색으로 그려집니다. rc5는 rc3와 rc4의 교집합이므로, 이 부분은 흰색과 빨간색이 겹쳐서 보일 것입니다.
    rectangle(img, rc6, (0, 255, 255)); // rc6 사각형을 img 이미지에 그립니다. (0, 255, 255)은 노란색을 나타내며, rc6 사각형의 테두리가 노란색으로 그려집니다. rc6는 rc3와 rc4의 합집합이므로, 이 부분은 흰색과 노란색이 겹쳐서 보일 것입니다.

    imshow("img", img);
    waitKey();
    return 0;
}

// 이 코드는 OpenCV의 Point_ 템플릿 클래스를 사용하여 정수형과 실수형 포인트를 생성하고, 포인트 간의 덧셈 연산을 수행하는 예제입니다.

// Point_ 클래스는 2D 공간에서의 점을 나타내며, 템플릿을 사용하여 다양한 데이터 타입을 지원합니다

// Point_ 클래스는 OpenCV에서 2D 공간에서의 점을 나타내는 데 사용되는 템플릿 클래스입니다. 이 클래스는 다양한 데이터 타입을 지원하며, 

// 주로 이미지 처리 및 컴퓨터 비전 작업에서 사용됩니다. 

// Point_ 클래스는 x와 y 좌표를 멤버 변수로 가지며, 다양한 연산자 오버로딩을 통해 포인트 간의 연산을 쉽게 수행할 수 있습니다. 

// 예를 들어, 포인트 간의 덧셈, 뺄셈, 스칼라 곱셈 등이 가능합니다. 또한, Point_ 클래스는 OpenCV의 다른 함수들과 함께 사용되어 이미지 내에서 특정 위치를 나타내거나, 

// 객체의 중심점 등을 표현하는 데 활용됩니다. 


