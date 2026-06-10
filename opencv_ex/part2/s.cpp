#include <iostream>
#include <opencv2/opencv.hpp>
#include "colors.hpp" // colors::WHITE가 정의되어 있다고 가정

using namespace std;
using namespace cv;

int main() {
    // 1. 원본 이미지 생성 (400x600 흰색)
    Mat src(400, 600, CV_8UC3, colors::WHITE);
    
    // 2. 사본 이미지용 변수 미리 생성
    Mat dst_clone;
    Mat dst_copyTo;

    cout << "=== [1차 복사] 변수가 비어있는 상태에서 복사 ===" << endl;
    
    dst_clone = src.clone();
    src.copyTo(dst_copyTo);

    // .data 포인터는 실제 픽셀 데이터가 저장된 메모리의 '시작 주소'를 가리킵니다.
    cout << "원본(src) 데이터 주소      : " << (void*)src.data << endl;
    cout << "clone 사본 데이터 주소     : " << (void*)dst_clone.data << " (새 주소)" << endl;
    cout << "copyTo 사본 데이터 주소    : " << (void*)dst_copyTo.data << " (새 주소)" << endl;
    cout << "--------------------------------------------------" << endl;

    // 1차 복사 결과: 두 함수 모두 처음에는 방이 없으므로 완전히 새로운 주소에 메모리를 할당합니다.


    cout << "\n=== [2차 복사] 사본에 이미 메모리가 있는 상태에서 재복사 ===" << endl;
    
    // 기존 주소를 기억해 둡니다.
    void* before_clone_addr = (void*)dst_clone.data;
    void* before_copyTo_addr = (void*)dst_copyTo.data;

    // 똑같이 한 번 더 복사를 수행합니다.
    dst_clone = src.clone();
    src.copyTo(dst_copyTo);

    cout << "[clone 결과]" << endl;
    cout << "복사 전 주소: " << before_clone_addr << " -> 복사 후 주소: " << (void*)dst_clone.data;
    if (before_clone_addr != dst_clone.data) {
        cout << " (★ 주소 바뀜! 기존 메모리 버리고 새로 할당함)" << endl;
    } else {
        cout << " (주소 유지)" << endl;
    }

    cout << "\n[copyTo 결과]" << endl;
    cout << "복사 전 주소: " << before_copyTo_addr << " -> 복사 후 주소: " << (void*)dst_copyTo.data;
    if (before_copyTo_addr == dst_copyTo.data) {
        cout << " (★ 주소 똑같음! 기존 메모리 공간에 알맹이만 덮어씀)" << endl;
    } else {
        cout << " (주소 바뀜)" << endl;
    }
    cout << "==================================================" << endl;

    return 0;
}
