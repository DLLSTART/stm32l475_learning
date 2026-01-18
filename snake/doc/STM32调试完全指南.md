# 🎮 STM32 调试完全指南 - 您能做什么

## 📺 **VSCode 调试界面布局**

启动调试后，VSCode 会显示多个面板：

```
┌─────────────────────────────────────────────────┐
│  顶部：调试工具栏                                │
│  ▶️ 继续 | ⏯️ 单步跳过 | ⏬ 单步进入 | ⏫ 单步跳出  │
└─────────────────────────────────────────────────┘
┌──────────────┬──────────────────────────────────┐
│ 左侧边栏：   │  中间：代码编辑器                │
│              │  （显示当前执行位置）             │
│ 1. 变量      │                                  │
│ 2. 监视      │  → 黄色箭头指示当前行            │
│ 3. 调用堆栈  │  🔴 红点表示断点                 │
│ 4. 断点      │                                  │
│ 5. 外设寄存器│                                  │
│ 6. 内存      │                                  │
└──────────────┴──────────────────────────────────┘
┌─────────────────────────────────────────────────┐
│ 底部：输出面板                                   │
│  OUTPUT | DEBUG CONSOLE | TERMINAL | PROBLEMS   │
└─────────────────────────────────────────────────┘
```

---

## 🎯 **1. 基本调试操作**

### 快捷键控制：

| 快捷键 | 功能 | 说明 |
|--------|------|------|
| **F5** | 继续运行 | 程序运行到下一个断点 |
| **F10** | 单步跳过 (Step Over) | 执行当前行，不进入函数 |
| **F11** | 单步进入 (Step Into) | 进入当前行的函数内部 |
| **Shift+F11** | 单步跳出 (Step Out) | 跳出当前函数 |
| **Shift+F5** | 停止调试 | 结束调试会话 |
| **Ctrl+Shift+F5** | 重启调试 | 重新烧录并启动 |

### 工具栏按钮：

```
▶️ 继续 (F5)          - 运行到下一个断点
⏯️ 暂停              - 暂停程序执行
🔄 重启 (Ctrl+Shift+F5) - 重新启动调试
⏹️ 停止 (Shift+F5)    - 停止调试
```

---

## 🔴 **2. 断点管理**

### 设置断点：

1. **普通断点**：
   - 在代码行号左侧**单击**设置红点
   - 程序会在此处暂停

2. **条件断点**：
   - 右键点击行号 → "添加条件断点"
   - 示例：`counter > 1000`（当 counter > 1000 时才暂停）

3. **日志点 (Logpoint)**：
   - 右键点击行号 → "添加日志点"
   - 示例：`counter = {counter}`（不暂停，只打印）

4. **数据断点（监视点）**：
   - 在 VARIABLES 面板右键变量 → "Break on Value Change"
   - 当变量值改变时暂停

### 管理断点：

- **查看所有断点**：左侧 "BREAKPOINTS" 面板
- **禁用断点**：点击断点前的复选框
- **删除断点**：再次点击行号左侧的红点

---

## 👁️ **3. 查看变量**

### 在 VARIABLES 面板：

自动显示当前作用域的所有变量：

```
▼ Local                      ← 局部变量
  counter: 1234
  status: 0
  temperature: 25.5

▼ Global                     ← 全局变量
  huart1: UART_HandleTypeDef
  hi2c1: I2C_HandleTypeDef
  
▼ Static                     ← 静态变量
  led_task_handle: 0x20001234
```

### 操作：

- **展开结构体**：点击变量左侧的 ▶️
- **修改变量值**：双击变量值，输入新值
- **添加到监视**：右键 → "Add to Watch"
- **以不同格式查看**：右键 → "View as" → 十六进制/二进制

---

## 🔍 **4. 监视表达式**

在 **WATCH** 面板添加表达式：

### 示例：

```
counter                      ← 监视单个变量
counter * 2                  ← 监视表达式
xPortGetFreeHeapSize()       ← 调用函数
*(uint32_t*)0x20000000       ← 监视内存地址
huart1.Instance->SR          ← 监视寄存器
```

### 添加方法：

1. 点击 WATCH 面板的 **+** 号
2. 输入表达式
3. 按回车

---

## 📚 **5. 调用堆栈 (Call Stack)**

在 **CALL STACK** 面板查看函数调用链：

```
▼ Thread #1 (main)
  > Led_Task_Entry() at led_task.c:45    ← 当前位置
    osDelay() at cmsis_os2.c:234
    vTaskDelay() at tasks.c:1456
    prvIdleTask() at tasks.c:3456
```

- **点击任何一层**：跳转到该函数的代码
- **查看每层的变量**：选中该层，VARIABLES 会更新

---

## 💾 **6. 查看内存**

### 在 DEBUG CONSOLE 中使用命令：

```gdb
# 查看内存（十六进制）
-exec x/16xw 0x20000000    # 查看地址 0x20000000 开始的 16 个字（32位）

# 查看内存（字符）
-exec x/32cb 0x20000000    # 查看 32 个字节（字符格式）

# 查看变量地址的内存
-exec x/4xw &counter       # 查看 counter 变量的内存
```

### 在 Cortex-Debug 的 MEMORY 面板：

1. 点击左侧的 **"CORTEX PERIPHERALS"**
2. 选择 **"Memory"**
3. 输入地址范围查看

---

## 🔧 **7. 查看寄存器**

### 在 REGISTERS 面板：

```
▼ Core Registers
  R0:  0x00000000
  R1:  0x20001234
  R2:  0x00000001
  R3:  0x080012AB
  R12: 0x00000000
  LR:  0x08001234
  PC:  0x08001456        ← 程序计数器（当前指令地址）
  PSR: 0x61000000

▼ FPU Registers          ← 浮点寄存器
  S0:  0.0
  S1:  25.5
```

### 修改寄存器：

- 双击寄存器值，输入新值

---

## 🖥️ **8. 查看外设寄存器**

### 在 CORTEX PERIPHERALS 面板：

```
▼ GPIOA                  ← GPIO 端口 A
  MODER:  0x12345678
  ODR:    0x000000FF     ← 输出数据寄存器
  IDR:    0x000000AB     ← 输入数据寄存器

▼ USART1                 ← 串口 1
  CR1:    0x0000002C
  SR:     0x000000C0     ← 状态寄存器
  DR:     0x00000000     ← 数据寄存器

▼ I2C1                   ← I2C 1
  CR1:    0x00000001
  SR1:    0x00000002
```

---

## 💬 **9. GDB 命令（在 DEBUG CONSOLE）**

### 查看信息命令：

```gdb
# 查看变量
-exec print counter              # 打印变量值
-exec print /x counter           # 十六进制格式
-exec print *ptr                 # 打印指针指向的值
-exec print sizeof(counter)      # 打印变量大小

# 查看内存
-exec x/16xw 0x20000000         # 查看内存（十六进制）
-exec x/16dw 0x20000000         # 查看内存（十进制）

# 查看寄存器
-exec info registers            # 查看所有寄存器
-exec info registers pc         # 查看 PC 寄存器

# 查看堆栈
-exec backtrace                 # 查看完整调用堆栈
-exec bt                        # 简写

# 查看线程（FreeRTOS 任务）
-exec info threads              # 查看所有线程/任务
```

### 控制执行命令：

```gdb
# 继续执行
-exec continue                  # 继续运行（F5）
-exec c                         # 简写

# 单步执行
-exec next                      # 单步跳过（F10）
-exec step                      # 单步进入（F11）
-exec finish                    # 单步跳出（Shift+F11）

# 运行到指定位置
-exec until 100                 # 运行到第 100 行
-exec advance main              # 运行到 main 函数
```

### 断点命令：

```gdb
# 设置断点
-exec break main.c:50           # 在 main.c 第 50 行设置断点
-exec break Led_Task_Entry      # 在函数入口设置断点
-exec break *0x08001234         # 在地址设置断点

# 条件断点
-exec break main.c:50 if counter > 100

# 查看断点
-exec info breakpoints          # 查看所有断点

# 删除断点
-exec delete 1                  # 删除断点 1
-exec clear main.c:50           # 删除指定行的断点
```

### 内存操作命令：

```gdb
# 修改内存
-exec set {int}0x20000000 = 0x1234
-exec set variable counter = 100

# 修改寄存器
-exec set $r0 = 0x12345678
```

---

## 📊 **10. FreeRTOS 任务信息**

### 查看任务列表：

在 DEBUG CONSOLE 输入：

```gdb
# 查看所有 FreeRTOS 任务
-exec info threads

# 输出示例：
  Id   Target Id         Frame 
* 1    Thread 1 "main"   Led_Task_Entry() at led_task.c:45
  2    Thread 2 "IMU"    Imu_Task_Entry() at imu_task.c:67
  3    Thread 3 "Idle"   prvIdleTask() at tasks.c:3456
```

### 切换到其他任务：

```gdb
-exec thread 2              # 切换到任务 2（IMU 任务）
# 然后可以查看该任务的变量和堆栈
```

---

## 📺 **11. 查看输出日志**

### OUTPUT 窗口（主要输出）：

点击底部的 **"OUTPUT"** 标签，下拉菜单选择：

1. **"Adapter Output"**：
   - OpenOCD 连接信息
   - 芯片识别信息
   - 烧录进度

2. **"SWO: ITM [port 0]"**（如果有）：
   - 所有 `printf` 输出
   - 任务日志
   - 调试信息

### DEBUG CONSOLE 窗口：

- GDB 命令和响应
- 部分程序输出

### 示例输出：

```
========================================
  STM32L475VET6 启动成功！
  编译时间: Jan 18 2026 15:35:00
  系统时钟: 80 MHz
  RAM使用: 9024 / 98304 字节
========================================

[LED Task] 任务启动
[IMU Task] 初始化 ICM20608...
[LED Task] 按键按下: 1
[LED Task] LED 切换

=== 内存监控 ===
FreeRTOS堆剩余: 14200 字节
LED任务栈剩余: 220 字
IMU任务栈剩余: 650 字
================
```

---

## 🔥 **12. 高级功能**

### 实时表达式监视（Live Watch）：

Cortex-Debug 扩展的特色功能，在程序运行时实时更新变量值！

- 在 WATCH 面板添加表达式
- 程序运行时会自动刷新（每秒 4 次）

### 反汇编视图：

```gdb
# 查看反汇编
-exec disassemble main         # 反汇编 main 函数
-exec disassemble /m main      # 带源码的反汇编
```

### SWO 输出配置：

在 `launch.json` 中已配置：

```json
"liveWatch": {
    "enabled": true,
    "samplesPerSecond": 4    ← 每秒刷新 4 次
}
```

---

## 🎯 **13. 常用调试场景**

### 场景 1：程序卡住了，找原因

```
1. 暂停程序（工具栏的 ⏯️ 按钮）
2. 查看 CALL STACK，看卡在哪个函数
3. 查看 VARIABLES，检查变量值
4. 在可疑位置设置断点
5. 重启调试（Ctrl+Shift+F5）
```

### 场景 2：变量值不对，查看修改过程

```
1. 右键变量 → "Break on Value Change"
2. 继续运行（F5）
3. 当变量被修改时，程序会自动暂停
4. 查看 CALL STACK 找到是哪里修改的
```

### 场景 3：检查 I2C/UART 通信

```
1. 在 I2C_Transmit 函数设置断点
2. 查看 CORTEX PERIPHERALS → I2C1 寄存器
3. 单步执行（F10），观察寄存器变化
4. 在 DEBUG CONSOLE 输入：
   -exec print *hi2c1.Instance
```

### 场景 4：查看任务堆栈使用情况

```
1. 暂停程序
2. 在 DEBUG CONSOLE 输入：
   -exec print uxTaskGetStackHighWaterMark(led_task_handle)
3. 或在 WATCH 面板添加：
   uxTaskGetStackHighWaterMark(led_task_handle)
```

---

## 📋 **14. 快速参考卡**

### 必记快捷键：

```
F5          - 继续运行 / 开始调试
F10         - 单步跳过
F11         - 单步进入
Shift+F11   - 单步跳出
Shift+F5    - 停止调试
```

### 必会操作：

```
✅ 设置断点        - 点击行号左侧
✅ 查看变量        - 左侧 VARIABLES 面板
✅ 添加监视        - 左侧 WATCH 面板
✅ 查看输出        - 底部 OUTPUT 窗口
✅ 执行 GDB 命令   - 底部 DEBUG CONSOLE
```

### 必知面板：

```
📊 VARIABLES       - 查看所有变量
🔍 WATCH           - 监视特定表达式
📚 CALL STACK      - 查看函数调用链
🔴 BREAKPOINTS     - 管理所有断点
🔧 REGISTERS       - 查看 CPU 寄存器
💾 MEMORY          - 查看内存内容
```

---

## 🎬 **现在开始您的调试之旅！**

### 建议的第一步：

1. ✅ **设置断点**：在 `main.c` 的 `MX_FREERTOS_Init()` 后设置断点
2. ✅ **按 F5 运行**到断点
3. ✅ **查看 VARIABLES**：看到所有初始化的变量
4. ✅ **按 F10**：单步执行，观察程序流程
5. ✅ **打开 OUTPUT**：查看 printf 输出

### 试试这些有趣的操作：

```
1. 在 LED 切换的地方设置断点，看 LED 状态变化
2. 监视 xPortGetFreeHeapSize() 表达式，看堆内存使用
3. 修改 counter 变量的值，看程序行为变化
4. 查看 FreeRTOS 任务列表，切换到不同任务查看
```

**祝您调试愉快！** 🚀✨
