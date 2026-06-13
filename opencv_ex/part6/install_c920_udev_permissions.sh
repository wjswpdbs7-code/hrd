#!/usr/bin/env bash
set -euo pipefail

RULE_FILE=/etc/udev/rules.d/99-logitech-c920-permissions.rules
USER_NAME=${SUDO_USER:-$USER}

sudo tee "$RULE_FILE" >/dev/null <<'RULE'
# Logitech C920 webcams for WSL/OpenCV
# C920 HD Pro Webcam: 046d:0892
SUBSYSTEM=="video4linux", ATTRS{idVendor}=="046d", ATTRS{idProduct}=="0892", MODE="0666", GROUP="video", TAG+="uaccess"
SUBSYSTEM=="usb", ATTR{idVendor}=="046d", ATTR{idProduct}=="0892", MODE="0666", GROUP="plugdev", TAG+="uaccess"

# C920 PRO HD Webcam: 046d:08e5
SUBSYSTEM=="video4linux", ATTRS{idVendor}=="046d", ATTRS{idProduct}=="08e5", MODE="0666", GROUP="video", TAG+="uaccess"
SUBSYSTEM=="usb", ATTR{idVendor}=="046d", ATTR{idProduct}=="08e5", MODE="0666", GROUP="plugdev", TAG+="uaccess"
RULE

sudo usermod -aG video "$USER_NAME"
sudo udevadm control --reload-rules || true
sudo udevadm trigger || true

# 현재 이미 붙어있는 노드에도 즉시 적용
for dev in /dev/video* /dev/media*; do
    [ -e "$dev" ] && sudo chmod 666 "$dev" || true
done

echo "installed: $RULE_FILE"
echo "current video node permissions:"
ls -l /dev/video* 2>/dev/null || true
echo
echo "중요: 그룹(video) 적용은 새 터미널 또는 Windows PowerShell에서 'wsl --shutdown' 후 재접속해야 완전히 반영됩니다."
echo "확인: id && ls -l /dev/video*"

