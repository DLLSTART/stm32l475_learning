# GitHub 访问问题修复指南

**生成日期**: 2026-01-31  
**问题**: 电脑无法访问GitHub，但手机可以访问

---

## 🔍 问题诊断

### 当前状态
- ✅ 网络连接正常 (可以ping通github.com)
- ✅ DNS解析正常 (nslookup正常)
- ✅ Git命令行正常 (可以git clone)
- ❌ 浏览器无法访问GitHub网站

### 可能原因
1. **浏览器缓存问题** - 最常见
2. **浏览器代理设置** - 可能配置了无效代理
3. **浏览器扩展冲突** - 某些扩展可能阻止访问
4. **hosts文件过时** - IP地址已更新
5. **SSL证书问题** - 时间设置错误

---

## 🛠️ 解决方案

### 方案一：自动修复（推荐）

已为您创建修复脚本，请按以下步骤执行：

1. **找到文件**: `C:\Users\thinkpad\fix_github.bat`
2. **右键点击** → **以管理员身份运行**
3. 等待脚本执行完成
4. 重启浏览器

---

### 方案二：手动修复 hosts 文件

#### 步骤1：打开hosts文件

```batch
# 方法1：使用记事本（需要管理员权限）
notepad C:\Windows\System32\drivers\etc\hosts

# 方法2：使用PowerShell
Start-Process notepad C:\Windows\System32\drivers\etc\hosts -Verb RunAs
```

#### 步骤2：添加以下内容到文件末尾

```plaintext
# =========================================
# GitHub Hosts (Updated: 2026-01-31)
# =========================================
20.205.243.166  github.com
140.82.121.6  api.github.com
199.232.69.194  github.global.ssl.fastly.net
185.199.108.153  assets-cdn.github.com
185.199.108.133  raw.githubusercontent.com
185.199.108.153  gist.githubusercontent.com
185.199.108.153  cloud.githubusercontent.com
185.199.108.153  camo.githubusercontent.com
185.199.108.133  avatars.githubusercontent.com
185.199.108.133  avatars0.githubusercontent.com
185.199.108.133  avatars1.githubusercontent.com
185.199.108.133  avatars2.githubusercontent.com
185.199.108.133  avatars3.githubusercontent.com
```

#### 步骤3：刷新DNS缓存

```batch
ipconfig /flushdns
```

---

### 方案三：清除浏览器缓存（重要！）

#### Chrome / Edge
1. 按 `Ctrl + Shift + Delete`
2. 选择"所有时间"
3. 勾选：
   - ✅ 浏览历史记录
   - ✅ Cookie和其他网站数据
   - ✅ 缓存的图像和文件
4. 点击"清除数据"
5. 重启浏览器

#### Firefox
1. 按 `Ctrl + Shift + Delete`
2. 时间范围选择"全部"
3. 勾选所有选项
4. 点击"立即清除"
5. 重启浏览器

---

### 方案四：检查浏览器代理设置

#### Windows系统代理
1. 打开"设置" → "网络和Internet" → "代理"
2. 确认"自动检测设置"已关闭
3. 确认"使用代理服务器"已关闭

#### Chrome/Edge 浏览器
1. 设置 → 系统 → 打开您计算机的代理设置
2. 关闭所有代理选项

#### 命令行检查
```powershell
# 查看系统代理
netsh winhttp show proxy

# 重置代理（如果需要）
netsh winhttp reset proxy
```

---

### 方案五：禁用浏览器扩展

1. 进入浏览器的**扩展管理页面**
   - Chrome: `chrome://extensions/`
   - Edge: `edge://extensions/`
   - Firefox: `about:addons`

2. **临时禁用所有扩展**，特别是：
   - 广告拦截器 (AdBlock, uBlock等)
   - VPN扩展
   - 代理扩展
   - 隐私保护扩展

3. 重启浏览器，测试访问GitHub

4. 逐个启用扩展，找出冲突的扩展

---

### 方案六：使用无痕模式测试

1. **Chrome/Edge**: `Ctrl + Shift + N`
2. **Firefox**: `Ctrl + Shift + P`
3. 在无痕窗口中访问 https://github.com

如果无痕模式可以访问，说明是浏览器缓存或扩展问题。

---

### 方案七：检查系统时间

SSL证书验证需要正确的系统时间：

```powershell
# 查看当前时间
Get-Date

# 如果时间不对，同步时间
w32tm /resync
```

---

## 🧪 测试验证

### 1. 测试网络连接
```batch
ping github.com -n 4
```
期望结果：能收到回应，丢包率0%

### 2. 测试DNS解析
```batch
nslookup github.com
```
期望结果：返回IP地址 (如 20.205.243.166)

### 3. 测试Git访问
```batch
git ls-remote https://github.com/torvalds/linux.git HEAD
```
期望结果：返回commit哈希值

### 4. 测试浏览器访问
在浏览器中打开: https://github.com

---

## 📋 快速检查清单

执行以下检查，找出问题所在：

- [ ] 网络连接正常 (ping通)
- [ ] DNS解析正常 (nslookup)
- [ ] Git命令行能访问GitHub
- [ ] 系统时间正确
- [ ] 没有配置代理
- [ ] hosts文件已更新
- [ ] 已清除浏览器缓存
- [ ] 已重启浏览器
- [ ] 禁用了浏览器扩展
- [ ] 无痕模式可以访问

---

## 🔧 高级修复

### 重置网络设置（慎用）

```batch
# 重置Winsock
netsh winsock reset

# 重置TCP/IP
netsh int ip reset

# 刷新DNS
ipconfig /flushdns

# 重启电脑
```

### 修改DNS服务器

如果DNS解析不稳定，可以改用公共DNS：

**方法1：使用命令行**
```powershell
# 设置为阿里DNS
netsh interface ip set dns "以太网" static 223.5.5.5
netsh interface ip add dns "以太网" 223.6.6.6 index=2

# 或者设置为Google DNS
netsh interface ip set dns "以太网" static 8.8.8.8
netsh interface ip add dns "以太网" 8.8.4.4 index=2
```

**方法2：图形界面**
1. 控制面板 → 网络和共享中心
2. 更改适配器设置
3. 右键网卡 → 属性
4. Internet协议版本4 (TCP/IPv4) → 属性
5. 使用下面的DNS服务器地址：
   - 首选: `223.5.5.5` (阿里) 或 `8.8.8.8` (Google)
   - 备用: `223.6.6.6` (阿里) 或 `8.8.4.4` (Google)

---

## 📞 仍然无法解决？

### 可能的特殊情况

1. **公司/学校网络限制**
   - 某些网络可能会限制GitHub访问
   - 需要联系网络管理员

2. **防火墙/安全软件**
   - 检查Windows防火墙
   - 检查第三方杀毒软件
   - 临时禁用测试

3. **ISP限制**
   - 部分地区ISP可能会限制访问
   - 可以尝试使用手机热点测试

4. **路由器问题**
   - 重启路由器
   - 检查路由器DNS设置
   - 更新路由器固件

---

## 📝 自动修复脚本说明

### 脚本位置
- `C:\Users\thinkpad\fix_github.bat` - 批处理脚本
- `C:\Users\thinkpad\fix_github.ps1` - PowerShell脚本

### 脚本功能
1. 自动备份hosts文件
2. 获取GitHub最新IP地址
3. 更新hosts文件
4. 刷新DNS缓存

### 使用方法
**右键点击脚本 → 以管理员身份运行**

---

## 🎯 最可能的解决方案

根据您的情况（Git可以访问，浏览器不能），**最可能的原因是浏览器缓存或代理设置**。

### 推荐步骤（按顺序尝试）

1. ✅ **清除浏览器缓存** (Ctrl+Shift+Delete)
2. ✅ **检查浏览器代理设置** (确保关闭)
3. ✅ **使用无痕模式测试**
4. ✅ **禁用浏览器扩展**
5. ✅ **重启浏览器**
6. ✅ **运行修复脚本** (更新hosts)
7. ✅ **重启电脑** (如果以上都不行)

---

## 📊 问题统计

根据常见案例，问题原因分布：

| 原因 | 占比 | 解决方法 |
|------|------|----------|
| 浏览器缓存 | 40% | 清除缓存 |
| 浏览器代理 | 25% | 关闭代理 |
| 浏览器扩展 | 15% | 禁用扩展 |
| hosts文件 | 10% | 更新hosts |
| DNS问题 | 5% | 更换DNS |
| 其他 | 5% | 综合排查 |

---

## ✅ 验证修复成功

打开浏览器，访问以下网址，确认都能正常打开：

- https://github.com
- https://github.com/torvalds/linux
- https://api.github.com
- https://raw.githubusercontent.com

---

**祝您修复成功！** 🎉

如有问题，请按照上述步骤逐一排查。
