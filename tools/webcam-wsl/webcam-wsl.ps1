# Web Camera <-> WSL quick switch / auto attach helper
# Target webcam from `usbipd list`: VID:PID 1d6c:1278  Web Camera, Mic-Web Camera
# Usage examples:
#   powershell -ExecutionPolicy Bypass -File .\webcam-wsl.ps1 menu
#   powershell -ExecutionPolicy Bypass -File .\webcam-wsl.ps1 bind-admin
#   powershell -ExecutionPolicy Bypass -File .\webcam-wsl.ps1 attach-auto
#   powershell -ExecutionPolicy Bypass -File .\webcam-wsl.ps1 detach

param(
    [ValidateSet('menu', 'status', 'bind-admin', 'attach', 'attach-auto', 'detach', 'install-task', 'uninstall-task')]
    [string]$Action = 'menu',
    [string]$HardwareId = '1d6c:1278',
    [string]$TaskName = 'Auto attach webcam to WSL'
)

$ErrorActionPreference = 'Stop'
$Usbipd = 'C:\Program Files\usbipd-win\usbipd.exe'
if (-not (Test-Path $Usbipd)) {
    $Usbipd = 'usbipd.exe'
}

function Invoke-Usbipd {
    param([string[]]$Arguments)
    Write-Host "> usbipd $($Arguments -join ' ')" -ForegroundColor DarkGray
    & $Usbipd @Arguments
}

function Show-Status {
    Invoke-Usbipd @('list')
}

function Bind-Admin {
    $ps = @"
& '$Usbipd' bind --hardware-id $HardwareId
Write-Host ''
Write-Host 'Bind done. Press Enter to close.'
Read-Host
"@
    $bytes = [System.Text.Encoding]::Unicode.GetBytes($ps)
    $encoded = [Convert]::ToBase64String($bytes)
    Start-Process powershell.exe -Verb RunAs -ArgumentList @('-NoProfile', '-ExecutionPolicy', 'Bypass', '-EncodedCommand', $encoded)
}

function Attach-Once {
    Invoke-Usbipd @('attach', '--wsl', '--hardware-id', $HardwareId)
}

function Attach-Auto {
    Write-Host 'Auto-attach mode: this PowerShell window/process keeps watching the webcam.' -ForegroundColor Yellow
    Write-Host 'Detach/unplug can be re-attached automatically while this process is alive.' -ForegroundColor Yellow
    Invoke-Usbipd @('attach', '--wsl', '--hardware-id', $HardwareId, '--auto-attach')
}

function Detach-ToWindows {
    Invoke-Usbipd @('detach', '--hardware-id', $HardwareId)
}

function Install-Task {
    $scriptPath = $PSCommandPath
    $arg = "-NoProfile -ExecutionPolicy Bypass -File `"$scriptPath`" attach-auto"
    $action = New-ScheduledTaskAction -Execute 'powershell.exe' -Argument $arg
    $trigger = New-ScheduledTaskTrigger -AtLogOn
    $settings = New-ScheduledTaskSettingsSet -AllowStartIfOnBatteries -DontStopIfGoingOnBatteries -ExecutionTimeLimit ([TimeSpan]::Zero)
    Register-ScheduledTask -TaskName $TaskName -Action $action -Trigger $trigger -Settings $settings -Description "Auto attach webcam VID:PID $HardwareId to WSL via usbipd" -Force | Out-Null
    Write-Host "Installed scheduled task: $TaskName" -ForegroundColor Green
    Write-Host 'It starts at Windows logon. Run detach when you want to give the camera back to Windows.'
}

function Uninstall-Task {
    Unregister-ScheduledTask -TaskName $TaskName -Confirm:$false
    Write-Host "Removed scheduled task: $TaskName" -ForegroundColor Green
}

function Menu {
    while ($true) {
        Clear-Host
        Write-Host 'Webcam WSL switcher' -ForegroundColor Cyan
        Write-Host "Target VID:PID: $HardwareId"
        Write-Host ''
        Show-Status
        Write-Host ''
        Write-Host '1) WSL에 연결 1회 attach'
        Write-Host '2) WSL에 자동 연결 attach-auto; 창이 열린 동안 재연결 유지'
        Write-Host '3) Windows로 돌려놓기 detach'
        Write-Host '4) 최초 1회 공유 등록 bind; 관리자 권한/UAC 필요'
        Write-Host '5) Windows 로그인 시 자동 WSL 연결 작업 등록'
        Write-Host '6) 자동 연결 작업 삭제'
        Write-Host 'Q) 종료'
        $choice = Read-Host '선택'
        switch ($choice.ToLowerInvariant()) {
            '1' { Attach-Once; Pause }
            '2' { Attach-Auto; Pause }
            '3' { Detach-ToWindows; Pause }
            '4' { Bind-Admin; Write-Host '관리자 창에서 bind 완료 후 돌아오세요.'; Pause }
            '5' { Install-Task; Pause }
            '6' { Uninstall-Task; Pause }
            'q' { return }
            default { Write-Host '잘못된 선택'; Pause }
        }
    }
}

switch ($Action) {
    'menu' { Menu }
    'status' { Show-Status }
    'bind-admin' { Bind-Admin }
    'attach' { Attach-Once }
    'attach-auto' { Attach-Auto }
    'detach' { Detach-ToWindows }
    'install-task' { Install-Task }
    'uninstall-task' { Uninstall-Task }
}
