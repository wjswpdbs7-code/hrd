#include "handpose_common.hpp"

int main(int argc, char **argv)
{
    // 첫 번째 Logitech C920. 숫자 인덱스 0이 /dev/video0 캡처 엔드포인트에 해당합니다.
    // 필요 시 실행 인자로 다른 장치를 줄 수 있습니다: ./56-1_handpose 4 또는 ./56-1_handpose /dev/video4
    return handpose_example::runHandPose("0", "56-1 HandPose C920", argc, argv);
}
