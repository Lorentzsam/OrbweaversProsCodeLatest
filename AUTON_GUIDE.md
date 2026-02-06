# 自动程序编写指南

## 当前自动程序

当前的 `autonomous()` 函数非常简单，只是前进1.5秒并启动收集器。

## 自动程序编写方法

### 方法 1：时间控制（简单，适合初学者）

使用 `pros::delay()` 控制时间，适合简单的动作序列。

**优点**：
- 简单易懂
- 不需要传感器
- 适合快速测试

**缺点**：
- 不精确（受电池电压、摩擦力影响）
- 难以调试
- 无法适应不同场地

### 方法 2：LemLib 精确移动（推荐）

使用 LemLib 库进行精确的位置控制和路径规划。

**优点**：
- 非常精确
- 使用编码器/IMU定位
- 可重复性好
- 支持复杂路径

**缺点**：
- 需要配置底盘和传感器
- 需要调参

### 方法 3：传感器反馈

使用传感器（距离、视觉等）来调整行为。

## 代码示例

### 示例 1：改进的时间控制自动程序

```cpp
void autonomous() {
    // 1. 启动收集器
    motorIntake.move(INTAKE_POWER);
    pros::delay(200); // 给收集器启动时间
    
    // 2. 前进收集物体
    drivetrain.move(DRIVE_POWER);
    pros::delay(2000); // 前进2秒
    
    // 3. 停止驱动，继续收集
    drivetrain.move(0);
    pros::delay(500);
    
    // 4. 后退
    drivetrain.move(-DRIVE_POWER);
    pros::delay(1000);
    
    // 5. 停止所有电机
    stopAllMotors();
}
```

### 示例 2：使用 LemLib 的精确移动（需要先配置底盘）

```cpp
// 首先需要在代码顶部配置底盘（在全局变量区域）
// 需要：IMU、编码器等传感器

void autonomous() {
    // 设置起始位置（根据你的起始位置调整）
    // chassis.setPose(0, 0, 0);
    
    // 移动到指定位置（x, y, 角度）
    // chassis.moveToPose(24, 0, 0, 4000);
    
    // 启动收集器
    motorIntake.move(INTAKE_POWER);
    
    // 移动到另一个位置
    // chassis.moveToPose(48, 24, 90, 4000);
    
    // 停止收集器
    motorIntake.move(0);
}
```

### 示例 3：组合动作序列

```cpp
void autonomous() {
    // 序列1：收集第一个物体
    motorIntake.move(INTAKE_POWER);
    drivetrain.move(DRIVE_POWER);
    pros::delay(1500);
    
    // 序列2：转向（通过左右轮不同速度）
    left_motors.move(DRIVE_POWER);
    right_motors.move(-DRIVE_POWER);
    pros::delay(800); // 调整时间来控制转向角度
    
    // 序列3：继续前进
    drivetrain.move(DRIVE_POWER);
    pros::delay(1000);
    
    // 序列4：停止并放下物体
    stopAllMotors();
    pros::delay(300);
    
    // 如果有机械臂，可以控制
    // motorArm.move(ARM_DOWN_POWER);
    // pros::delay(500);
    
    // 序列5：后退
    drivetrain.move(-DRIVE_POWER);
    pros::delay(1000);
    
    // 最终停止
    stopAllMotors();
}
```

## 调试技巧

1. **逐步测试**：一次只测试一个动作
2. **使用 LCD 显示**：`pros::lcd::set_text()` 显示状态
3. **调整时间**：根据实际效果调整延迟时间
4. **记录数据**：记录每次测试的结果

## 常见动作模式

### 前进/后退
```cpp
drivetrain.move(DRIVE_POWER);      // 前进
drivetrain.move(-DRIVE_POWER);     // 后退
pros::delay(time_ms);
drivetrain.move(0);
```

### 转向
```cpp
// 左转
left_motors.move(-DRIVE_POWER);
right_motors.move(DRIVE_POWER);
pros::delay(time_ms);

// 右转
left_motors.move(DRIVE_POWER);
right_motors.move(-DRIVE_POWER);
pros::delay(time_ms);
```

### 收集物体
```cpp
motorIntake.move(INTAKE_POWER);    // 正转收集
motorIntake.move(-INTAKE_POWER);   // 反转吐出
motorIntake.move(0);               // 停止
```

### 机械臂控制
```cpp
motorArm.move(ARM_UP_POWER);       // 上升
motorArm.move(ARM_DOWN_POWER);      // 下降
motorArm.move(0);                   // 停止
```

### 气动控制
```cpp
tube_piston.set_value(true);       // 伸出
tube_piston.set_value(false);      // 收回
```

## 建议

1. **从简单开始**：先写一个简单的自动程序测试
2. **逐步增加复杂度**：一次添加一个动作
3. **测试每个动作**：确保每个动作都按预期工作
4. **记录参数**：记录每个动作的时间和功率值
5. **考虑使用 LemLib**：如果需要精确控制，学习使用 LemLib

## 下一步

1. 根据你的比赛任务设计自动程序流程
2. 在代码中实现每个动作
3. 在场地中测试和调整
4. 优化时间和功率参数
