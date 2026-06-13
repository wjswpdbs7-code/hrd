#!/usr/bin/env bash
set -euo pipefail

# OpenCV C++ 예제 실행 환경 설정 스크립트
# 사용법: cd /home/jjy_laptop/hrd/opencv_ex && ./setup_opencv_env.sh

if ! command -v sudo >/dev/null 2>&1; then
  echo "sudo가 필요합니다. 아래 패키지를 관리자 권한으로 설치해 주세요." >&2
  echo "apt-get update && apt-get install -y build-essential cmake pkg-config libopencv-dev libopencv-contrib-dev libzbar-dev fonts-nanum" >&2
  exit 1
fi

sudo apt-get update
sudo apt-get install -y \
  build-essential \
  cmake \
  pkg-config \
  libopencv-dev \
  libopencv-contrib-dev \
  libzbar-dev \
  fonts-nanum

cd /home/jjy_laptop/hrd
cmake -S . -B build
cmake --build build -j"$(nproc)"

cat <<'MSG'

설정 완료.
실행 예시:
  cd /home/jjy_laptop/hrd
  ./build/opencv_ex/01_hello_world
  ./build/opencv_ex/part2/15_keyboard

GUI 예제(imshow/waitKey)는 DISPLAY가 필요합니다. WSL에서는 WSLg 또는 X 서버가 켜져 있어야 합니다.
MSG
