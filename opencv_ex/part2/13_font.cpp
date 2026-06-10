#include </home/korea_hrd_1_12/hrd/opencv_ex/part2/colors.hpp>
#include <iostream>
#include <opencv2/opencv.hpp>
#include <opencv2/freetype.hpp>

using namespace std;
using namespace cv;

String folderPath = "/home/korea_hrd_1_12/opencv/data/";

int main()
{
    Mat img(400, 600, CV_8UC3, colors::WHITE); // 400x600 크기의 흰색 배경 이미지 생성

    int a = 0, b = 0, c = 0;

    while (true)
    {
        img.setTo(colors::WHITE); // 배경 그리기
        putText(img, "This is kuBig2026 test TEXT.", Point(20 + a/10, 50), FONT_HERSHEY_SIMPLEX, 2 + a/100.0, colors::GREEN); // 녹색 텍스트 그리기
        putText(img, "This is kuBig2026 test TEXT.", Point(20 + a/10, 100), FONT_ITALIC, 2 + a/100.0, colors::RED); // 빨간색 이탤릭체 텍스트 그리기
        putText(img, "This is kuBig2026 test TEXT.", Point(20 + a/10, 150), FONT_HERSHEY_DUPLEX, 3 + a/100.0, colors::BLUE); // 파란색 복잡한 텍스트 그리기
        putText(img, "This is kuBig2026 test TEXT.", Point(20 + a/10, 200), FONT_HERSHEY_PLAIN, 4 + a/100.0, colors::BLACK); // 검은색 작은 텍스트 그리기

        imshow("img", img);
        if (waitKey(33) == 27)
            break;
        a += 1;
        b -= 1;
        c += 3;
    }
    destroyAllWindows();
    return 0;
}

// 각각의 인자는 다음과 같습니다:
// - img: 텍스트를 그릴 이미지입니다.
// - "This is kuBig2026 test TEXT.": 그릴 텍스트 문자열
// - Point(20 + a, 50): 텍스트의 시작 위치입니다. x 좌표는 20에서 시작하여 a만큼 이동하고, y 좌표는 50입니다.
// - FONT_HERSHEY_SIMPLEX: 텍스트의 글꼴입니다. OpenCV에서 제공하는 다양한 글꼴 중 하나를 선택할 수 있습니다.
// - 2: 텍스트의 크기입니다. 숫자가 클수록 텍스트가 커집니다.
// - colors::GREEN: 텍스트의 색상입니다. colors.hpp에서 정의된 색상 상수를 사용할 수 있습니다. 여기서는 녹색으로 설정되어 있습니다.

/// 한글을 사용하려면 시스템에 한글 글꼴이 설치되어 있어야 하며, OpenCV가 해당 글꼴을 인식할 수 있어야 합니다. 또한, putText 함수는 기본적으로 ASCII 문자만 지원하므로, 한글을 제대로 표시하려면 추가적인 설정이 필요할 수 있습니다. 예를 들어, FreeType 라이브러리를 사용하여 TrueType 글꼴을 로드하고 사용할 수 있습니다.