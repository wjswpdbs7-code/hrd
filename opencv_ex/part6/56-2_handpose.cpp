#include "handpose_common.hpp"

int main(int argc, char **argv)
{
    // 두 번째 Logitech C920. 숫자 인덱스 2가 /dev/video2 캡처 엔드포인트에 해당합니다.
    // /dev/video1, /dev/video3은 메타데이터 노드라 일반 캡처용이 아닙니다.
    // 필요 시 실행 인자로 다른 장치를 줄 수 있습니다: ./56-2_handpose 6 또는 ./56-2_handpose /dev/video6
    return handpose_example::runHandPose("2", "56-2 HandPose C920", argc, argv);
}
