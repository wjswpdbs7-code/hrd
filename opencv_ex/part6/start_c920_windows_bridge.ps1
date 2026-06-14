# Logitech C920 Windows -> WSL MJPEG bridge.
# Run in Windows PowerShell after detaching C920 from WSL:
#   usbipd detach --busid 1-2
#   powershell -ExecutionPolicy Bypass -File C:\path\to\start_c920_windows_bridge.ps1
# Requires ffmpeg on Windows PATH. Install once with:
#   winget install --id Gyan.FFmpeg -e

param(
    [string]$CameraName = "HD Pro Webcam C920",
    [int]$Port = 8090,
    [int]$Width = 640,
    [int]$Height = 480,
    [int]$Fps = 30
)

$ffmpeg = Get-Command ffmpeg -ErrorAction SilentlyContinue
if (-not $ffmpeg) {
    Write-Error "ffmpeg is not installed on Windows PATH. Install: winget install --id Gyan.FFmpeg -e"
    exit 1
}

Write-Host "Checking DirectShow camera names..."
ffmpeg -hide_banner -list_devices true -f dshow -i dummy 2>&1 | Select-String -Pattern "video"

Write-Host "Starting MJPEG bridge for '$CameraName' at http://0.0.0.0:$Port/feed.mjpg"
Write-Host "Keep this PowerShell window open while WSL reads the stream."

& ffmpeg -hide_banner -f dshow `
    -video_size "${Width}x${Height}" `
    -framerate $Fps `
    -vcodec mjpeg `
    -i "video=$CameraName" `
    -an -vcodec mjpeg -q:v 5 -f mpjpeg -listen 1 "http://0.0.0.0:$Port/feed.mjpg"
