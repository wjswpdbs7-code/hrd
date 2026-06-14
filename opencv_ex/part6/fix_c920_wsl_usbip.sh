#!/usr/bin/env bash
set -euo pipefail

# Logitech C920 WSL/usbip recovery and performance test.
# Run from repo root: bash opencv_ex/part6/fix_c920_wsl_usbip.sh
# It reloads uvcvideo with bandwidth/streaming quirks, re-attaches C920 via usbipd,
# then runs the 58_c920_stability_test target.

REPO_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
DEVICE="${CAM_DEVICE:-/dev/video0}"
VIDPID_REGEX='046d:(08e5|0892)'

echo "[1/6] Build test executable"
cmake -S "$REPO_ROOT" -B "$REPO_ROOT/build" -DCMAKE_EXPORT_COMPILE_COMMANDS=ON >/dev/null
cmake --build "$REPO_ROOT/build" --target 58_c920_stability_test -j"$(nproc)"

echo "[2/6] Stop current Linux users of /dev/video* if any"
if command -v fuser >/dev/null 2>&1; then
  sudo fuser -k /dev/video* 2>/dev/null || true
fi

echo "[3/6] Reload uvcvideo with C920-friendly WSL/usbip options"
# quirks=128 is UVC_QUIRK_FIX_BANDWIDTH; nodrop=1 keeps incomplete frames visible for diagnosis.
sudo modprobe -r uvcvideo 2>/dev/null || true
sudo modprobe uvcvideo quirks=128 nodrop=1 timeout=5000

echo "[4/6] Re-attach Logitech C920 from Windows usbipd"
BUSID="$(powershell.exe -NoProfile -Command "usbipd list" 2>/dev/null | tr -d '\r' | awk -v re="$VIDPID_REGEX" '$0 ~ re {print $1; exit}')"
if [[ -n "${BUSID:-}" ]]; then
  echo "  detected BUSID=$BUSID"
  powershell.exe -NoProfile -Command "usbipd detach --busid $BUSID" >/dev/null 2>&1 || true
  sleep 2
  powershell.exe -NoProfile -Command "usbipd attach --wsl --busid $BUSID" | tr -d '\r'
  sleep 3
else
  echo "  WARN: C920 busid not found in usbipd list; skipping attach"
fi

echo "[5/6] Device and control state"
v4l2-ctl --list-devices || true
v4l2-ctl -d "$DEVICE" --set-ctrl=auto_exposure=1,exposure_dynamic_framerate=0,exposure_time_absolute="${CAM_EXPOSURE:-3}",gain="${CAM_GAIN:-255}" || true
v4l2-ctl -d "$DEVICE" --get-ctrl=auto_exposure,exposure_dynamic_framerate,exposure_time_absolute,gain || true

echo "[6/6] Run pass/fail test"
TEST_SECONDS="${TEST_SECONDS:-5}" CAM_EXPOSURE="${CAM_EXPOSURE:-3}" CAM_GAIN="${CAM_GAIN:-255}" \
  C920_OUT="$REPO_ROOT/opencv_ex/part6/c920_test_output" \
  "$REPO_ROOT/build/opencv_ex/part6/58_c920_stability_test" "$DEVICE"
