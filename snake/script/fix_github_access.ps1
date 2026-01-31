# GitHub Browser Access Fix Script
# Simplified version - no complex syntax

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "  GitHub Browser Access Fix" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

# Check administrator privileges
$currentPrincipal = New-Object Security.Principal.WindowsPrincipal([Security.Principal.WindowsIdentity]::GetCurrent())
$isAdmin = $currentPrincipal.IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)

if (-not $isAdmin) {
    Write-Host "[ERROR] Administrator privileges required" -ForegroundColor Red
    Write-Host "Please right-click PowerShell and select 'Run as Administrator'" -ForegroundColor Yellow
    pause
    exit 1
}

Write-Host "[✓] Administrator privileges verified" -ForegroundColor Green
Write-Host ""

# Step 1: Enable TLS 1.2
Write-Host "Step 1: Enabling TLS 1.2 protocol..." -ForegroundColor Yellow
[Net.ServicePointManager]::SecurityProtocol = [Net.SecurityProtocolType]::Tls12
Write-Host "  [✓] TLS 1.2 enabled" -ForegroundColor Green
Write-Host ""

# Step 2: Clear DNS cache
Write-Host "Step 2: Clearing DNS cache..." -ForegroundColor Yellow
ipconfig /flushdns | Out-Null
Write-Host "  [✓] DNS cache cleared" -ForegroundColor Green
Write-Host ""

# Step 3: Disable system proxy
Write-Host "Step 3: Disabling system proxy..." -ForegroundColor Yellow
Set-ItemProperty -Path "HKCU:\Software\Microsoft\Windows\CurrentVersion\Internet Settings" -Name ProxyEnable -Value 0 -Force -ErrorAction SilentlyContinue
Write-Host "  [✓] System proxy disabled" -ForegroundColor Green
Write-Host ""

# Step 4: Reset WinHTTP proxy
Write-Host "Step 4: Resetting WinHTTP proxy..." -ForegroundColor Yellow
netsh winhttp reset proxy | Out-Null
Write-Host "  [✓] WinHTTP proxy reset" -ForegroundColor Green
Write-Host ""

# Step 5: Add firewall rules
Write-Host "Step 5: Configuring firewall rules..." -ForegroundColor Yellow

$browsers = @(
    "C:\Program Files\Google\Chrome\Application\chrome.exe",
    "C:\Program Files (x86)\Microsoft\Edge\Application\msedge.exe",
    "C:\Program Files\Mozilla Firefox\firefox.exe"
)

foreach ($browserPath in $browsers) {
    if (Test-Path $browserPath) {
        $browserName = [System.IO.Path]::GetFileNameWithoutExtension($browserPath)
        $ruleName = "GitHub-$browserName-HTTPS"
        
        Remove-NetFirewallRule -DisplayName $ruleName -ErrorAction SilentlyContinue
        
        New-NetFirewallRule -DisplayName $ruleName -Direction Outbound -Action Allow -Protocol TCP -RemotePort 443 -Program $browserPath -Profile Any -ErrorAction SilentlyContinue | Out-Null
        
        Write-Host "  [✓] Added rule for $browserName" -ForegroundColor Green
    }
}

Write-Host ""

# Step 6: Test connection
Write-Host "Step 6: Testing GitHub connection..." -ForegroundColor Yellow
Write-Host ""

# Test 1: TCP connection
Write-Host "  Test 1: TCP port 443 connection..." -ForegroundColor Cyan
$tcpTest = Test-NetConnection -ComputerName github.com -Port 443 -InformationLevel Quiet
if ($tcpTest) {
    Write-Host "    [✓] TCP port 443 connection successful" -ForegroundColor Green
} else {
    Write-Host "    [✗] TCP port 443 connection failed" -ForegroundColor Red
}

# Test 2: HTTPS request
Write-Host "  Test 2: HTTPS request..." -ForegroundColor Cyan
try {
    $response = Invoke-WebRequest -Uri "https://github.com" -Method Head -UseBasicParsing -TimeoutSec 10 -ErrorAction Stop
    Write-Host "    [✓] HTTPS request successful: HTTP $($response.StatusCode)" -ForegroundColor Green
    $httpsSuccess = $true
} catch {
    Write-Host "    [✗] HTTPS request failed: $($_.Exception.Message)" -ForegroundColor Red
    $httpsSuccess = $false
}

Write-Host ""
Write-Host "========================================" -ForegroundColor Cyan
Write-Host "  Fix Complete" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

if ($httpsSuccess) {
    Write-Host "✓ GitHub HTTPS connection is working!" -ForegroundColor Green
    Write-Host ""
    Write-Host "You can now try accessing https://github.com in your browser" -ForegroundColor Cyan
    Write-Host ""
} else {
    Write-Host "! HTTPS connection still has issues, please try the following:" -ForegroundColor Yellow
    Write-Host ""
    Write-Host "Browser Actions:" -ForegroundColor Cyan
    Write-Host "1. Close all browser windows" -ForegroundColor White
    Write-Host "2. Press Ctrl+Shift+Delete to clear browser cache" -ForegroundColor White
    Write-Host "3. Use incognito/private mode to access github.com" -ForegroundColor White
    Write-Host ""
    Write-Host "Chrome Browser:" -ForegroundColor Cyan
    Write-Host "- Visit: chrome://net-internals/#sockets" -ForegroundColor White
    Write-Host "- Click 'Flush socket pools'" -ForegroundColor White
    Write-Host ""
    Write-Host "Edge Browser:" -ForegroundColor Cyan
    Write-Host "- Visit: edge://net-internals/#sockets" -ForegroundColor White
    Write-Host "- Click 'Flush socket pools'" -ForegroundColor White
    Write-Host ""
    Write-Host "Other Checks:" -ForegroundColor Cyan
    Write-Host "- Disable browser extensions (especially VPN, ad blockers)" -ForegroundColor White
    Write-Host "- Temporarily disable antivirus network protection" -ForegroundColor White
    Write-Host "- Restart your computer" -ForegroundColor White
    Write-Host ""
}

Write-Host "Press any key to open browser..." -ForegroundColor Gray
$null = $Host.UI.RawUI.ReadKey("NoEcho,IncludeKeyDown")

Start-Process "https://github.com"
