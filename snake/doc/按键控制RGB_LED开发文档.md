# 陀螺仪倾斜检测LED指示功能使用说明

## 🎯 功能概述

**实现效果**：
- 🔵 **开发板水平放置** → **蓝灯常亮**
- 🟢 **开发板向左倾斜** → **绿灯常亮**
- 🔴 **开发板向右倾斜** → **红灯常亮**

---

## 📐 检测原理

### **使用欧拉角中的 Roll 角（横滚角）**

```
Roll 角物理含义：
- Roll = 0°     → 水平放置
- Roll < -15°   → 向左倾斜（负角度）
- Roll > +15°   → 向右倾斜（正角度）
```

### **检测阈值**

```c
#define TILT_THRESHOLD_LEVEL   15.0f   /* ±15度内视为水平 */
#define TILT_THRESHOLD_LEFT    15.0f   /* Roll < -15度为左倾 */
#define TILT_THRESHOLD_RIGHT   15.0f   /* Roll > +15度为右倾 */
```

**可视化**：

```
        左倾 ←     水平     → 右倾
              ←  (±15°)  →
    
    -45°    -15°     0°    +15°    +45°
     🟢      |       🔵      |       🔴
   绿灯亮    |     蓝灯亮    |     红灯亮
```

---

## 🔄 工作流程

```
1. IMU任务每1秒读取传感器数据
   ↓
2. 使用互补滤波算法计算四元数
   ↓
3. 四元数转换为欧拉角（Roll, Pitch, Yaw）
   ↓
4. 根据 Roll 角判断倾斜状态：
   - Roll < -15°  → 左倾状态
   - -15° ≤ Roll ≤ +15°  → 水平状态
   - Roll > +15°  → 右倾状态
   ↓
5. 状态改变时切换LED：
   - 左倾 → 关闭所有灯 → 绿灯亮
   - 水平 → 关闭所有灯 → 蓝灯亮
   - 右倾 → 关闭所有灯 → 红灯亮
```

---

## 📺 串口输出示例

### **开发板水平放置**

```
[IMU #10] ========== Sensor Data ==========
[IMU #10] Accel Raw:  X=    12  Y=   -45  Z=  4096 LSB
[IMU #10] Gyro  Raw:  X=     3  Y=    -2  Z=     1 LSB
[IMU #10] Temp  Raw:    1380 LSB
[IMU #10] Accel Unit: X=+0.029  Y=-0.108  Z=+9.806 m/s²
[IMU #10] Gyro  Unit: X=+0.18 Y=-0.12 Z=+0.06 deg/s
[IMU #10] Temp  Unit: +29.35 Celsius
[IMU #10] Quaternion: q0=+0.9998 q1=+0.0012 q2=-0.0055 q3=+0.0001
[IMU #10] Euler Angles: Roll=+0.14 Pitch=-0.63 Yaw=+0.01 deg
[IMU #10] ** TILT STATE: LEVEL (Blue LED ON) **          ← 状态提示
[IMU #10] ====================================
```

**LED状态**: 🔵 蓝灯亮

---

### **开发板向左倾斜（Roll < -15°）**

```
[IMU #25] ========== Sensor Data ==========
[IMU #25] Accel Raw:  X= -1234  Y=   -45  Z=  3876 LSB
[IMU #25] Gyro  Raw:  X=    15  Y=    -8  Z=     3 LSB
[IMU #25] Temp  Raw:    1382 LSB
[IMU #25] Accel Unit: X=-2.952  Y=-0.108  Z=+9.273 m/s²
[IMU #25] Gyro  Unit: X=+0.91 Y=-0.49 Z=+0.18 deg/s
[IMU #25] Temp  Unit: +29.38 Celsius
[IMU #25] Quaternion: q0=+0.9863 q1=-0.1650 q2=-0.0055 q3=+0.0001
[IMU #25] Euler Angles: Roll=-19.02 Pitch=-0.63 Yaw=+0.01 deg
[IMU #25] ** TILT STATE: LEFT TILT (Green LED ON) **     ← 状态提示
[IMU #25] ====================================
```

**LED状态**: 🟢 绿灯亮

---

### **开发板向右倾斜（Roll > +15°）**

```
[IMU #40] ========== Sensor Data ==========
[IMU #40] Accel Raw:  X= +1345  Y=   -52  Z=  3765 LSB
[IMU #40] Gyro  Raw:  X=   -12  Y=     5  Z=    -2 LSB
[IMU #40] Temp  Raw:    1385 LSB
[IMU #40] Accel Unit: X=+3.218  Y=-0.124  Z=+9.008 m/s²
[IMU #40] Gyro  Unit: X=-0.73 Y=+0.30 Z=-0.12 deg/s
[IMU #40] Temp  Unit: +29.41 Celsius
[IMU #40] Quaternion: q0=+0.9863 q1=+0.1650 q2=-0.0055 q3=+0.0001
[IMU #40] Euler Angles: Roll=+19.02 Pitch=-0.63 Yaw=+0.01 deg
[IMU #40] ** TILT STATE: RIGHT TILT (Red LED ON) **      ← 状态提示
[IMU #40] ====================================
```

**LED状态**: 🔴 红灯亮

---

## 🎨 LED引脚定义

```c
/* 红色 LED - PE7 */
#define LED_R_GPIO_PORT     GPIOE
#define LED_R_GPIO_PIN      GPIO_PIN_7

/* 绿色 LED - PE8 */
#define LED_G_GPIO_PORT     GPIOE
#define LED_G_GPIO_PIN      GPIO_PIN_8

/* 蓝色 LED - PE9 */
#define LED_B_GPIO_PORT     GPIOE
#define LED_B_GPIO_PIN      GPIO_PIN_9
```

---

## ⚙️ 配置参数

### **倾斜阈值调整**

在 `imu_task.c` 中：

```c
/* 可根据需要调整这些阈值 */
#define TILT_THRESHOLD_LEVEL    15.0f   /* 水平判定阈值（±15度） */
#define TILT_THRESHOLD_LEFT     15.0f   /* 左倾阈值（-15度） */
#define TILT_THRESHOLD_RIGHT    15.0f   /* 右倾阈值（+15度） */
```

**建议值**：
- **高灵敏度**: 5-10度（快速响应，可能频繁切换）
- **中等灵敏度**: 15度（当前默认，平衡）
- **低灵敏度**: 30-45度（需要明显倾斜才切换）

---

### **采样率调整**

当前采样率为 **1秒/次**，可能响应较慢。

**修改方法**：

在 `imu_task.h` 中：

```c
/* 修改采样周期 */
#define IMU_TASK_SAMPLE_PERIOD_MS    100   /* 改为100ms (10Hz) */
```

**建议值**：
- **高响应**: 50-100ms（快速检测）
- **平衡**: 200-500ms（适中）
- **省电**: 1000ms（当前值，延迟1秒）

---

## 🔍 倾斜检测逻辑

### **核心代码**

```c
/* Determine tilt state based on Roll angle */
if (quaternion.roll < -TILT_THRESHOLD_LEFT) {
    current_state = TILT_STATE_LEFT;      // 左倾
} else if (quaternion.roll > TILT_THRESHOLD_RIGHT) {
    current_state = TILT_STATE_RIGHT;     // 右倾
} else {
    current_state = TILT_STATE_LEVEL;     // 水平
}

/* Update LED only when state changes */
if (current_state != last_state) {
    switch (current_state) {
        case TILT_STATE_LEVEL:
            LED_ALL_OFF();
            LED_B_ON();  /* 蓝灯 - 水平 */
            printf("** TILT STATE: LEVEL (Blue LED ON) **\r\n");
            break;
            
        case TILT_STATE_LEFT:
            LED_ALL_OFF();
            LED_G_ON();  /* 绿灯 - 左倾 */
            printf("** TILT STATE: LEFT TILT (Green LED ON) **\r\n");
            break;
            
        case TILT_STATE_RIGHT:
            LED_ALL_OFF();
            LED_R_ON();  /* 红灯 - 右倾 */
            printf("** TILT STATE: RIGHT TILT (Red LED ON) **\r\n");
            break;
    }
    last_state = current_state;
}
```

**关键点**：
- 使用 `static` 变量 `last_state` 记住上次状态
- 仅在状态**改变时**才切换LED和打印日志
- 避免频繁切换和日志输出

---

## 🧪 测试方法

### **1. 测试水平状态**

1. 将开发板平放在桌面上
2. 观察：**蓝灯应该亮起**
3. 串口输出：`** TILT STATE: LEVEL (Blue LED ON) **`
4. Roll 角应该在 **-15° 到 +15°** 之间

---

### **2. 测试左倾状态**

1. 将开发板**向左侧倾斜**（逆时针旋转，从正面看）
2. 倾斜角度 > 15度
3. 观察：**绿灯应该亮起**（蓝灯熄灭）
4. 串口输出：`** TILT STATE: LEFT TILT (Green LED ON) **`
5. Roll 角应该 **< -15°**（负数）

---

### **3. 测试右倾状态**

1. 将开发板**向右侧倾斜**（顺时针旋转，从正面看）
2. 倾斜角度 > 15度
3. 观察：**红灯应该亮起**（绿灯熄灭）
4. 串口输出：`** TILT STATE: RIGHT TILT (Red LED ON) **`
5. Roll 角应该 **> +15°**（正数）

---

### **4. 测试状态切换**

1. 从水平 → 左倾 → 水平 → 右倾 → 水平
2. 每次倾斜保持2-3秒
3. 观察LED按顺序切换：🔵 → 🟢 → 🔵 → 🔴 → 🔵
4. 串口应该输出对应的状态变化日志

---

## 🐛 常见问题

### **Q1: LED不切换或反应很慢**

**原因**: 采样周期为1秒，响应较慢

**解决方案**:
```c
// 在 imu_task.h 中修改
#define IMU_TASK_SAMPLE_PERIOD_MS    100  // 改为100ms
```

---

### **Q2: LED频繁闪烁**

**原因**: 开发板处于临界角度（接近±15度），Roll角在阈值附近波动

**解决方案1**: 增大阈值范围
```c
#define TILT_THRESHOLD_LEVEL    20.0f  // 增大到20度
```

**解决方案2**: 添加滞后（Hysteresis）
```c
// 使用不同的进入和退出阈值
#define TILT_ENTER_THRESHOLD    15.0f  // 进入倾斜状态的阈值
#define TILT_EXIT_THRESHOLD     10.0f  // 退出倾斜状态的阈值
```

---

### **Q3: Roll 角读数不准确**

**原因**: 
1. 陀螺仪零点漂移
2. 初始姿态不对

**解决方案**:
1. 开机时将开发板**水平放置**，等待3-5秒让传感器稳定
2. 定期重启校准
3. 实现零点校准功能（静止时记录偏移）

---

### **Q4: 左右倾方向相反**

**原因**: 坐标系定义或传感器安装方向

**解决方案**: 反转判断逻辑
```c
if (quaternion.roll > TILT_THRESHOLD_LEFT) {        // 改为 >
    current_state = TILT_STATE_LEFT;
} else if (quaternion.roll < -TILT_THRESHOLD_RIGHT) {  // 改为 <
    current_state = TILT_STATE_RIGHT;
}
```

---

## 🎓 扩展功能建议

### **1. 添加前后倾斜检测**

使用 **Pitch 角**检测前后倾斜：

```c
if (quaternion.pitch < -15.0f) {
    // 向前倾斜
    LED_ALL_OFF();
    LED_R_ON();
} else if (quaternion.pitch > 15.0f) {
    // 向后倾斜
    LED_ALL_OFF();
    LED_G_ON();
}
```

---

### **2. 多级倾斜指示**

用LED颜色表示倾斜程度：

```c
if (fabs(quaternion.roll) < 10.0f) {
    LED_B_ON();  // 接近水平 - 蓝灯
} else if (fabs(quaternion.roll) < 30.0f) {
    LED_G_ON();  // 中度倾斜 - 绿灯
} else {
    LED_R_ON();  // 严重倾斜 - 红灯
}
```

---

### **3. 水平仪功能**

显示精确的倾斜角度：

```c
if (fabs(quaternion.roll) < 1.0f && fabs(quaternion.pitch) < 1.0f) {
    LED_B_ON();  // 完全水平（±1度内）
    printf("LEVEL: ±1°\r\n");
} else if (fabs(quaternion.roll) < 5.0f && fabs(quaternion.pitch) < 5.0f) {
    LED_G_ON();  // 接近水平（±5度内）
    printf("NEAR LEVEL: ±5°\r\n");
} else {
    LED_R_ON();  // 不水平
    printf("NOT LEVEL: Roll=%.2f° Pitch=%.2f°\r\n", 
           quaternion.roll, quaternion.pitch);
}
```

---

### **4. 姿态稳定检测**

检测开发板是否静止：

```c
// 检测陀螺仪是否静止（角速度接近0）
bool is_stable = (fabs(imu_data.gyro_x) < 5.0f &&
                  fabs(imu_data.gyro_y) < 5.0f &&
                  fabs(imu_data.gyro_z) < 5.0f);

if (is_stable) {
    // 静止时才进行倾斜检测（避免快速旋转时误判）
    // ... 倾斜检测逻辑 ...
}
```

---

## 📊 技术细节

### **Roll 角的计算**

在 `icm20608.c` 的 `Icm20608_UpdateQuaternion()` 函数中：

```c
// 四元数转欧拉角公式
quat->roll = atan2(2.0f * (quat->q0 * quat->q1 + quat->q2 * quat->q3),
                   1.0f - 2.0f * (quat->q1 * quat->q1 + quat->q2 * quat->q2)) 
             * 57.29578f;  // 弧度转度数
```

---

### **坐标系定义**

```
    Z轴（向上）
    ↑
    |
    |_____ Y轴（向前）
   /
  /
X轴（向右）

Roll角定义：
- 绕X轴旋转
- 向右倾斜为正（+）
- 向左倾斜为负（-）
```

---

## ✅ 功能验证清单

- [ ] 开发板水平放置，蓝灯亮
- [ ] 向左倾斜 > 15度，绿灯亮
- [ ] 向右倾斜 > 15度，红灯亮
- [ ] 从左倾回到水平，LED从绿变蓝
- [ ] 从右倾回到水平，LED从红变蓝
- [ ] 状态变化时串口输出正确的日志
- [ ] Roll角读数符合实际倾斜方向

---

## 🎉 总结

**已实现功能**:
- ✅ 实时倾斜检测（基于Roll角）
- ✅ 三种状态：水平、左倾、右倾
- ✅ LED可视化指示（蓝/绿/红）
- ✅ 串口日志输出状态变化
- ✅ 状态变化时才切换LED（避免频繁切换）

**配置参数**:
- 倾斜阈值: ±15度（可调）
- 采样周期: 1000ms（建议改为100ms）
- LED任务优先级: Low（不干扰IMU检测）

**下一步优化建议**:
1. 缩短采样周期到100-200ms，提高响应速度
2. 添加滞后功能，避免临界状态下的LED闪烁
3. 考虑添加前后倾斜检测（使用Pitch角）
4. 实现陀螺仪零点校准功能

---

**现在可以测试倾斜检测功能了！** 🚀

将开发板左右倾斜，观察LED颜色变化和串口输出！
