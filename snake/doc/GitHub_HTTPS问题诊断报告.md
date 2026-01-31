# GitHub HTTPS访问问题 - 诊断报告

**生成时间**: 2026-01-31  
**问题状态**: 🔴 **Port 443 (HTTPS) 被阻止**

---

## 🔍 问题诊断结果

### ✅ 正常的部分
- ✅ 网络连接正常
- ✅ DNS解析正常 (github.com → 20.205.243.166)
- ✅ HTTP端口80可以连接
- ✅ Git命令行可以工作 (使用了其他机制)
- ✅ 没有配置代理服务器
- ✅ 系统时间正常

### ❌ 发现的问题
- ❌ **HTTPS端口443被阻止** ← **核心问题**
- ❌ 无法建立到github.com:443的TCP连接
- ❌ 所有HTTPS请求超时
- ❌ Invoke-WebRequest无法访问GitHub

---

## 🎯 问题根源

**端口443 (HTTPS)被阻止或过滤**

可能的原因：
1. **Windows防火墙规则** - 最可能
2. **路由器防火墙** - 可能
3. **ISP限制** - 较少见
4. **网络设备中间人** - 公司/学校网络

---

## 🛠️ 解决方案

### 方案一：运行自动修复脚本（推荐）

已创建专门的修复脚本：

**文件位置**: `C:\Users\thinkpad\fix_github_https.bat`

**使用方法**:
1. 找到文件 `C:\Users\thinkpad\fix_github_https.bat`
2. **右键点击** → **以管理员身份运行**
3. 等待执行完成
4. **重启电脑**（必须！）
5. 重启后测试访问GitHub

**脚本功能**:
- ✅ 添加防火墙规则允许443端口
- ✅ 重置Winsock和TCP/IP栈
- ✅ 刷新DNS缓存
- ✅ 测试连接

---

### 方案二：手动配置防火墙

#### 步骤1：打开Windows防火墙

```powershell
# 方法1：使用控制面板
control firewall.cpl

# 方法2：使用PowerShell（管理员）
Start-Process "firewall.cpl"
```

#### 步骤2：添加出站规则

1. 打开"Windows Defender 防火墙"
2. 点击"高级设置"
3. 选择"出站规则"
4. 点击右侧"新建规则..."
5. 选择"端口" → 下一步
6. 选择"TCP"，特定远程端口: `443` → 下一步
7. 选择"允许连接" → 下一步
8. 全部勾选(域、专用、公用) → 下一步
9. 名称: `Allow HTTPS (443)` → 完成

#### 步骤3：使用命令行添加（更快）

```batch
REM 以管理员身份运行CMD，执行以下命令：

REM 允许所有程序的HTTPS出站连接
netsh advfirewall firewall add rule name="Allow HTTPS Out" dir=out action=allow protocol=TCP remoteport=443

REM 允许浏览器的HTTPS连接
netsh advfirewall firewall add rule name="Allow Browsers HTTPS" dir=out action=allow protocol=TCP remoteport=443 program="C:\Program Files\Google\Chrome\Application\chrome.exe"

netsh advfirewall firewall add rule name="Allow Edge HTTPS" dir=out action=allow protocol=TCP remoteport=443 program="C:\Program Files (x86)\Microsoft\Edge\Application\msedge.exe"
```

---

### 方案三：临时禁用防火墙测试

⚠️ **仅用于诊断，不要长期禁用！**

```powershell
# 以管理员身份运行PowerShell

# 临时禁用防火墙（所有配置文件）
Set-NetFirewallProfile -Profile Domain,Public,Private -Enabled False

# 测试访问GitHub
Test-NetConnection -ComputerName github.com -Port 443

# 重新启用防火墙
Set-NetFirewallProfile -Profile Domain,Public,Private -Enabled True
```

**如果禁用防火墙后可以访问**，说明确实是防火墙问题，请使用方案一或方案二。

---

### 方案四：检查路由器设置

如果修改防火墙后仍无法访问，可能是路由器阻止了：

1. **访问路由器管理页面**
   - 通常是: `http://192.168.1.1` 或 `http://192.168.0.1` 或 `http://192.168.2.1`
   - 输入路由器密码登录

2. **检查防火墙/安全设置**
   - 查看是否有阻止HTTPS的规则
   - 查看是否有端口过滤
   - 查看是否有URL过滤阻止GitHub

3. **检查家长控制/访问控制**
   - 某些路由器可能配置了访问限制
   - 将您的设备添加到白名单

4. **更新路由器固件**
   - 旧固件可能有bug
   - 访问厂商网站下载最新固件

---

### 方案五：使用手机热点测试

为了确认是本地网络问题还是系统问题：

1. **打开手机热点**
2. **电脑连接到手机热点**
3. **测试访问GitHub**

**结果判断**:
- ✅ 如果手机热点可以访问 → 问题在本地网络(路由器/ISP)
- ❌ 如果手机热点也不能访问 → 问题在电脑系统(防火墙/软件)

---

## 🧪 测试脚本

### 快速测试端口443

创建文件 `test_port443.ps1`:

```powershell
Write-Host "Testing GitHub Port 443..." -ForegroundColor Cyan

$hosts = @("github.com", "api.github.com", "raw.githubusercontent.com")

foreach ($host in $hosts) {
    Write-Host "`nTesting: $host" -ForegroundColor Yellow
    
    # Test port 443
    try {
        $tcpClient = New-Object System.Net.Sockets.TcpClient
        $connect = $tcpClient.BeginConnect($host, 443, $null, $null)
        $wait = $connect.AsyncWaitHandle.WaitOne(3000, $false)
        
        if ($wait -and $tcpClient.Connected) {
            Write-Host "  Port 443: OPEN" -ForegroundColor Green
            $tcpClient.Close()
        } else {
            Write-Host "  Port 443: BLOCKED" -ForegroundColor Red
        }
    } catch {
        Write-Host "  Port 443: ERROR - $($_.Exception.Message)" -ForegroundColor Red
    }
}
```

运行测试:
```powershell
powershell -ExecutionPolicy Bypass -File test_port443.ps1
```

---

## 📋 完整修复步骤（推荐顺序）

### 第一步：运行自动修复
```batch
1. 右键 C:\Users\thinkpad\fix_github_https.bat
2. 以管理员身份运行
3. 等待完成
```

### 第二步：重启电脑
```
重启是必须的！网络栈重置需要重启才能生效
```

### 第三步：测试访问
```powershell
# 测试端口
Test-NetConnection -ComputerName github.com -Port 443

# 测试HTTPS
Invoke-WebRequest -Uri "https://github.com" -UseBasicParsing
```

### 第四步：如果仍不行，手机热点测试
```
切换到手机热点，看是否能访问
```

### 第五步：检查路由器
```
登录路由器管理页面，检查防火墙设置
```

---

## 🔧 高级诊断命令

### 检查防火墙规则

```powershell
# 查看所有出站规则
Get-NetFirewallRule -Direction Outbound | Where-Object { $_.Enabled -eq 'True' } | Select-Object DisplayName, Action

# 查看端口443的规则
Get-NetFirewallRule | Where-Object { $_.DisplayName -like "*443*" } | Format-Table -AutoSize

# 查看阻止的连接
Show-NetFirewallRule | Where-Object { $_.Action -eq 'Block' -and $_.Direction -eq 'Outbound' }
```

### 检查网络连接

```powershell
# 追踪路由
tracert github.com

# 测试TCP连接
Test-NetConnection -ComputerName github.com -Port 443 -InformationLevel Detailed

# 查看活动连接
netstat -ano | findstr "443"
```

### 检查TLS/SSL设置

```powershell
# 检查支持的TLS版本
[Net.ServicePointManager]::SecurityProtocol

# 启用所有TLS版本
[Net.ServicePointManager]::SecurityProtocol = [Net.SecurityProtocolType]::Tls12 -bor [Net.SecurityProtocolType]::Tls11 -bor [Net.SecurityProtocolType]::Tls
```

---

## ⚠️ 重要说明

### 为什么Git可以工作？

Git使用了不同的网络栈和连接方式：
- 可能使用了HTTP端口80
- 可能使用了SSH端口22
- Git有自己的SSL/TLS实现
- 不受Windows防火墙某些规则限制

### 为什么ping可以但HTTPS不行？

- Ping使用ICMP协议（不同于TCP）
- Ping不受端口限制影响
- HTTPS需要TCP端口443
- 防火墙可能只阻止了特定端口

---

## 📞 如果以上都无法解决

### 可能的特殊情况

1. **公司/学校网络**
   - 可能有网络策略阻止HTTPS
   - 可能需要配置代理
   - 联系网络管理员

2. **ISP限制**
   - 部分ISP可能限制HTTPS访问
   - 尝试使用VPN
   - 联系ISP客服

3. **恶意软件**
   - 某些恶意软件会劫持HTTPS
   - 运行杀毒软件全盘扫描
   - 使用Malwarebytes等专业工具

4. **系统损坏**
   - Windows系统文件损坏
   - 运行系统文件检查：
     ```batch
     sfc /scannow
     DISM /Online /Cleanup-Image /RestoreHealth
     ```

---

## 📊 诊断数据

### 网络状态
- **DNS**: 正常 (github.com → 20.205.243.166)
- **Ping**: 正常 (97ms, 0%丢包)
- **Port 80**: ✅ 可连接
- **Port 443**: ❌ **被阻止**

### 系统状态
- **代理**: 未配置
- **防火墙**: Domain(启用), Private(禁用), Public(启用)
- **杀毒**: Windows Defender
- **TLS**: 支持TLS 1.2

### 测试结果
```
[PASS] ping github.com
[PASS] nslookup github.com
[PASS] TCP connect to github.com:80
[FAIL] TCP connect to github.com:443
[FAIL] HTTPS to https://github.com
[FAIL] HTTPS to https://api.github.com
```

---

## ✅ 总结

**核心问题**: Windows防火墙或路由器阻止了HTTPS端口443

**解决方案**:
1. ✅ 运行修复脚本 `fix_github_https.bat`（管理员）
2. ✅ 重启电脑
3. ✅ 测试访问
4. ✅ 如不行，用手机热点测试定位问题
5. ✅ 检查路由器设置

**预期结果**: 修复后应该能正常访问GitHub网站

---

**文档创建时间**: 2026-01-31  
**状态**: 等待用户执行修复并反馈结果
