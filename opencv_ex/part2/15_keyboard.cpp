#include <iostream>
#include <opencv2/opencv.hpp> 
#include "colors.hpp" 

using namespace std;
using namespace cv;

String folderPath = "/home/korea_hrd_1_12/hrd/opencv_ex/data/";

int main()
{
    Mat img = imread(folderPath + "lenna.bmp"); // 이미지 파일 읽기
    if (img.empty()) {
        cout << "Could not open or find the image" << endl;
        return -1;
    }

    namedWindow("img"); // "img"라는 이름의 창 생성
    
    double fps = 1.0; // ★ 1초마다 프레임을 보여주기 위해 1.0 FPS로 설정
    double needed_tick_ms; 
    double start_tick; 
    int keycode; 
    
    // 첫 FPS 계산을 위한 초기화
    int64 i = getTickCount(); 

    while (true) {
        start_tick = getTickCount(); // 루프 시작 시점의 틱 수 저장
        
        // 이미지 출력
        imshow("img", img); 

        // 루프 내 연산에 걸린 시간 계산 (밀리초 단위)
        double elapsed_ms = (getTickCount() - start_tick) * 1000.0 / getTickFrequency();
        
        // ★ 1000ms(1초)에서 연산 시간을 뺀 만큼 대기 (값이 음수가 되지 않도록 max 처리)
        needed_tick_ms = max(1.0, (1000.0 / fps) - elapsed_ms);

        // 필요한 시간만큼 키 입력 대기 (실질적으로 여기서 약 1초간 멈춥니다)
        keycode = waitKey(cvRound(needed_tick_ms)); 
        
        if (keycode == 27){ // ESC 키 종료
            break;
        }
        if (keycode == 'v' || keycode == 'V') {
            img = ~img; // 'v' 또는 'V' 키가 입력되면 이미지 반전
        }
        
        if (keycode != -1) {
            cout << "Keycode: " << keycode << endl; 
        }

        // ★ 현재 프레임의 FPS 출력 후, 다음 프레임 측정을 위해 기준점 i를 현재 시간으로 갱신
        int64 current_tick = getTickCount();
        cout << "fps: " << getTickFrequency() / (current_tick - i) << endl; 
        i = current_tick; 
    }

    destroyAllWindows(); 
    return 0;
}
