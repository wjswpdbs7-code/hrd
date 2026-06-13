#!/usr/bin/env bash
set -euo pipefail

# Logitech C920 두 번째 캡처 노드(/dev/video2)가 root:video 0660이면
# 현재 사용자(jjy_laptop)가 video 그룹에 없어서 프로그램이 열 수 없습니다.
# 이 스크립트는 영구 해결을 위해 사용자를 video 그룹에 추가하고,
# 현재 연결된 장치 권한도 즉시 열어줍니다.

sudo usermod -aG video "$USER"
sudo chmod 666 /dev/video0 /dev/video1 /dev/video2 /dev/video3 2>/dev/null || true

echo "권한 적용 완료. 새 터미널/WSL 재로그인 후 id 명령에 video 그룹이 보여야 합니다."
echo "확인: id && v4l2-ctl -d /dev/video2 --stream-mmap=4 --stream-count=10 --stream-to=/dev/null"
