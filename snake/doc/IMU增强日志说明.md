# IMU任务日志优化说明

## 📋 优化概述

**优化时间**: 2026-01-18  
**优化目标**: 减少无用日志，仅在关键状态变化时输出

---

## ✅ 已实现的优化

### 1. **取消定期日志输出**
```c
// ❌ 已移除：每10次采样输出一次
if (g_sample_count % 10 == 0) {
    printf("[IMU] Sample #%lu - Roll: %+.1f deg\r\n", ...);
}
```

### 2. **仅输出状态变化**
现在只有在灯语状态变化时才输出日志：

```c
// ✅ 新逻辑：仅在状态切换时输出
if (current_state != last_state) {
    printf("[IMU] *** TILT CHANGED: ... ***\r\n");
}
```

---

## 🎯 日志输出场景

### 场景1: 从水平到左倾
```
[IMU #123] *** TILT CHANGED: LEVEL -> LEFT TILT ***
[IMU] Roll: -16.45 deg (Threshold: -15 deg) | Green LED ON
```

**触发条件**: Roll角度 < -15度

---

### 场景2: 从左倾回到水平
```
[IMU #456] *** TILT CHANGED: LEFT -> LEVEL ***
[IMU] Roll: -12.30 deg (Change: +4.15 deg) | Blue LED ON
```

**触发条件**: Roll角度回到 -13度到+13度之间 (考虑滞后带)

---

### 场景3: 从水平到右倾
```
[IMU #789] *** TILT CHANGED: LEVEL -> RIGHT TILT ***
[IMU] Roll: +17.82 deg (Threshold: +15 deg) | Red LED ON
```

**触发条件**: Roll角度 > +15度

---

### 场景4: 从右倾回到水平
```
[IMU #1012] *** TILT CHANGED: RIGHT -> LEVEL ***
[IMU] Roll: +12.67 deg (Change: -5.15 deg) | Blue LED ON
```

**触发条件**: Roll角度回到 -13度到+13度之间

---

### 场景5: 从左倾直接到右倾 (大幅度翻转)
```
[IMU #1345] *** TILT CHANGED: LEFT -> RIGHT TILT ***
[IMU] Roll: +18.90 deg (Threshold: +15 deg) | Red LED ON
```

**触发条件**: Roll角度从 < -15度 跨越到 > +15度

---

## 🔧 增强的倾斜检测逻辑

### **滞后带机制 (Hysteresis)**

为了防止在阈值附近抖动，增加了2度的滞后带：

```c
#define TILT_THRESHOLD_LEFT    15.0f  // 左倾阈值
#define TILT_THRESHOLD_RIGHT   15.0f  // 右倾阈值
#define TILT_HYSTERESIS        2.0f   // 滞后带
```

**工作原理**:

| 当前状态 | 退出条件 | Roll角度范围 |
|---------|---------|-------------|
| LEVEL   | Roll < -15° | 进入LEFT    |
| LEVEL   | Roll > +15° | 进入RIGHT   |
| LEFT    | Roll > -13° | 回到LEVEL   |
| LEFT    | Roll > +13° | 直接到RIGHT |
| RIGHT   | Roll < +13° | 回到LEVEL   |
| RIGHT   | Roll < -13° | 直接到LEFT  |

**优点**:
1. 防止在阈值附近反复切换LED
2. 提高状态稳定性
3. 更符合人体感知

---

## 📊 日志信息说明

### **Roll角度**
```
Roll: +17.82 deg
      ↑     ↑
      符号  角度值
```
- **正值 (+)**: 向右倾斜
- **负值 (-)**: 向左倾斜
- **0附近**: 水平放置

---

### **角度变化量**
```
Change: +4.15 deg
        ↑     ↑
        方向  变化量
```
- **正值**: 向右转动
- **负值**: 向左转动
- **绝对值**: 转动幅度

---

### **阈值提示**
```
Threshold: -15 deg  // 左倾阈值
Threshold: +15 deg  // 右倾阈值
```
显示触发当前状态的阈值

---

### **LED状态**
```
| Green LED ON   // 绿灯亮 (左倾)
| Blue LED ON    // 蓝灯亮 (水平)
| Red LED ON     // 红灯亮 (右倾)
```

---

## 🧪 测试场景

### 测试1: 基本倾斜检测
1. 开发板水平放置 → 蓝灯亮
2. 向左倾斜 > 15度 → 绿灯亮，输出日志
3. 回到水平 → 蓝灯亮，输出日志
4. 向右倾斜 > 15度 → 红灯亮，输出日志

**预期日志**:
```
[IMU #X] *** TILT CHANGED: LEVEL -> LEFT TILT ***
[IMU #Y] *** TILT CHANGED: LEFT -> LEVEL ***
[IMU #Z] *** TILT CHANGED: LEVEL -> RIGHT TILT ***
```

---

### 测试2: 阈值边缘抖动
1. 开发板缓慢向左倾斜
2. 在15度附近轻微晃动

**预期行为**:
- 首次超过15度 → 输出日志，LED切换
- 在13-17度之间晃动 → **不输出日志**，LED保持
- 回到13度以内 → 输出日志，LED切换

**无滞后带的问题** (已解决):
```
[IMU] LEFT    // 15.1度
[IMU] LEVEL   // 14.9度
[IMU] LEFT    // 15.0度
[IMU] LEVEL   // 14.8度
// 反复切换，体验很差
```

**有滞后带的效果** (当前实现):
```
[IMU] LEFT    // 15.1度 (进入LEFT)
// ... 在13-17度晃动，无日志 ...
[IMU] LEVEL   // 12.8度 (退出LEFT)
```

---

### 测试3: 快速翻转
1. 开发板从左倾 (-20度) 快速翻转到右倾 (+20度)

**预期日志**:
```
[IMU #100] *** TILT CHANGED: LEVEL -> LEFT TILT ***
[IMU] Roll: -20.34 deg | Green LED ON

[IMU #150] *** TILT CHANGED: LEFT -> RIGHT TILT ***
[IMU] Roll: +20.12 deg | Red LED ON
```

---

## 📈 性能优化效果

### **日志输出频率对比**

| 模式 | 输出频率 | 串口负载 | 可读性 |
|------|---------|---------|--------|
| **旧模式** (每10次) | ~1次/10秒 | 高 | 低 (大量冗余) |
| **新模式** (状态变化) | ~1次/状态变化 | 极低 | 高 (仅关键信息) |

### **典型使用场景**

**场景**: 开发板保持水平，偶尔倾斜测试

| 时间 | 旧模式日志数 | 新模式日志数 |
|------|------------|-------------|
| 1分钟 | ~6条 | 0-2条 |
| 10分钟 | ~60条 | 0-10条 |
| 1小时 | ~360条 | 0-50条 |

**结论**: 新模式减少 **80-100%** 的冗余日志输出

---

## 🎓 使用建议

### 1. **调试IMU功能**
如果需要查看实时角度数据，可以临时启用详细日志：
```c
// 在 imu_task.c 的 #if 0 改为 #if 1
#if 1  /* Enable detailed IMU data for debugging */
    printf("[IMU #%lu] Roll: %+.2f deg\r\n", ...);
#endif
```

### 2. **调整倾斜阈值**
修改 `imu_task.h`:
```c
#define TILT_THRESHOLD_LEFT   20.0f  // 增加到20度
#define TILT_THRESHOLD_RIGHT  20.0f
```

### 3. **调整滞后带**
修改 `imu_task.c`:
```c
#define TILT_HYSTERESIS  3.0f  // 增加到3度 (更稳定)
```

---

## ✅ 当前配置摘要

```c
倾斜检测阈值:     ±15 度
滞后带:           2 度
采样周期:         1000 ms (1秒)
日志模式:         仅状态变化
LED指示:
  - 蓝灯: 水平 (-13° ~ +13°)
  - 绿灯: 左倾 (< -15°)
  - 红灯: 右倾 (> +15°)
```

---

**优化效果**: 串口输出清爽，仅显示关键状态变化，便于观察LCD调试日志！ 🎯
