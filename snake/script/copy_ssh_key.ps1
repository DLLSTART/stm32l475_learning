#!/usr/bin/env pwsh
# SSH Public Key Copy Tool

Write-Host ""
Write-Host "========================================" -ForegroundColor Cyan
Write-Host "  SSH Public Key Copy Tool" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

$publicKeyPath = "$env:USERPROFILE\.ssh\id_ed25519.pub"

if (!(Test-Path $publicKeyPath)) {
    Write-Host "[ERROR] Public key file not found" -ForegroundColor Red
    Write-Host "  Path: $publicKeyPath" -ForegroundColor Yellow
    Write-Host ""
    Write-Host "Please generate SSH key pair first:" -ForegroundColor Yellow
    Write-Host "  ssh-keygen -t ed25519 -C 'your_email@example.com'" -ForegroundColor White
    Write-Host ""
    exit 1
}

# Copy to clipboard
$publicKey = Get-Content $publicKeyPath
$publicKey | Set-Clipboard

Write-Host "[SUCCESS] SSH public key copied to clipboard!" -ForegroundColor Green
Write-Host ""

Write-Host "You can now paste it to:" -ForegroundColor Cyan
Write-Host "  * GitHub:  https://github.com/settings/keys" -ForegroundColor White
Write-Host "  * GitLab:  https://gitlab.com/-/profile/keys" -ForegroundColor White
Write-Host "  * Gitee:   https://gitee.com/profile/sshkeys" -ForegroundColor White
Write-Host ""

Write-Host "Public Key Content:" -ForegroundColor Yellow
Write-Host "----------------------------------------" -ForegroundColor Gray
Write-Host $publicKey -ForegroundColor White
Write-Host "----------------------------------------" -ForegroundColor Gray
Write-Host ""

Write-Host "Key Type: " -NoNewline
Write-Host "ED25519" -ForegroundColor Green
Write-Host "Key Length: " -NoNewline
Write-Host "256 bits" -ForegroundColor Green
Write-Host ""

# Show fingerprint
Write-Host "Key Fingerprint:" -ForegroundColor Cyan
$gitBinPath = "D:\Git\usr\bin"
if (Test-Path "$gitBinPath\ssh-keygen.exe") {
    $oldPath = $env:Path
    $env:Path = "$gitBinPath;$env:Path"
    & ssh-keygen -lf $publicKeyPath 2>$null
    $env:Path = $oldPath
}
Write-Host ""

Write-Host "Press Ctrl+V to paste to target website" -ForegroundColor Yellow
Write-Host ""
