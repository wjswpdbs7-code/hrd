#!/usr/bin/env bash
set -euo pipefail

# Fix WSL permissions for the webcam passed through by usbipd.
# Target webcam: VID:PID 1d6c:1278
# Usage:
#   cd /home/jjy_laptop/hrd/tools/webcam-wsl
#   ./install-wsl-webcam-udev.sh

RULE_FILE=/etc/udev/rules.d/99-wsl-webcam-1d6c-1278.rules

# usbipd-win의 WSL attach가 WSL 안에서 usbip 도구를 필요로 할 수 있다.
# WSL 커널 버전(예: *-microsoft-standard-WSL2)과 정확히 맞는 linux-tools-$(uname -r)
# 패키지는 보통 없으므로, Ubuntu에서는 linux-tools-virtual을 설치한다.
sudo apt-get update
sudo apt-get install -y linux-tools-common linux-tools-virtual hwdata

# 일부 환경에서는 usbip가 PATH에 바로 잡히지 않아 최신 linux-tools의 usbip를 연결한다.
if ! command -v usbip >/dev/null 2>&1; then
  USBIP_BIN=$(find /usr/lib/linux-tools* -type f -name usbip 2>/dev/null | sort -V | tail -n 1 || true)
  if [ -n "${USBIP_BIN:-}" ]; then
    sudo ln -sf "$USBIP_BIN" /usr/local/bin/usbip
  fi
fi

sudo tee "$RULE_FILE" >/dev/null <<'RULE'
# Web Camera, Mic-Web Camera passed through from Windows by usbipd-win
# Keep /dev/video* accessible to normal users.
SUBSYSTEM=="video4linux", ATTRS{idVendor}=="1d6c", ATTRS{idProduct}=="1278", MODE="0666", GROUP="video", TAG+="uaccess"
SUBSYSTEM=="usb", ATTR{idVendor}=="1d6c", ATTR{idProduct}=="1278", MODE="0666", GROUP="plugdev", TAG+="uaccess"
RULE

sudo udevadm control --reload-rules || true
sudo udevadm trigger || true

# Apply immediately to currently attached nodes, if present.
for dev in /dev/video*; do
  if [ -e "$dev" ]; then
    sudo chmod 666 "$dev" || true
  fi
done

printf 'Installed %s\n' "$RULE_FILE"
if command -v usbip >/dev/null 2>&1; then
  printf 'usbip available at: %s\n' "$(command -v usbip)"
else
  printf 'Warning: usbip command is still not found. Check linux-tools-virtual installation.\n'
fi
printf 'Current video devices:\n'
ls -l /dev/video* 2>/dev/null || printf '  /dev/video* not present yet. Attach the webcam to WSL, then check again.\n'
