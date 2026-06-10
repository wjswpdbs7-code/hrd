#include "colors.hpp"
#include <iostream>
#include <opencv2/opencv.hpp>

using namespace std;
using namespace cv;

String folderPath = "/home/korea_hrd_1_12/hrd/opencv_ex/data/";

void on_mouse(int event, int x, int y, int flags, void* userdata); 


int main()
{
    
    Mat img = imread(folderPath + "lenna.bmp");
    namedWindow("img");
    setMouseCallback("img", on_mouse, (void*)&img); // "img" 창에 마우스 콜백 함수 등록


    while (true)
    {
        imshow("img", img);
        if (waitKey(30) == 27) // ESC 키 입력 시 종료
            break;
    }
    destroyAllWindows();
    return 0;
}

void on_mouse(int event, int x, int y, int flags, void* userdata) {
    Mat *img = (Mat*)userdata;
    static int num_clicks = 0; // 클릭 횟수를 저장하는 정적 변수
    static Point ptOld; // 이전 클릭 위치를 저장하는 정적 변수
    static bool pushed; // 마우스 버튼이 눌렸는지 여부를 저장하는 정적 변수

    cout << "Mouse event 발생" << num_clicks++ << endl; // 마우스 이벤트가 발생할 때마다 메시지 출력
    switch(event){
        case EVENT_LBUTTONDOWN:
            ptOld = Point(x, y); // 클릭 위치 저장
            pushed = true; // 버튼이 눌렸음을 표시
            break;
        case EVENT_LBUTTONUP:
            pushed = false; // 버튼이 떼졌음을 표시
            break;
        case EVENT_MOUSEMOVE:
            if(pushed){ // 버튼이 눌린 상태에서 마우스가 움직이면
                line(*img, ptOld, Point(x, y), colors::RED, 2); // 이전 위치에서 현재 위치까지 빨간 선 그리기
                ptOld = Point(x, y); // 현재 위치를 이전 위치로 업데이트
            }
            break;
    }
}
//각각 인자는 다음과 같습니다
// 이벤트(예: 마우스 클릭), 
// x 좌표, 
// y 좌표, 
// 이벤트 플래그(예: 어떤 버튼이 눌렸는지), 
// 사용자 데이터(여기서는 Mat 객체의 포인터)

