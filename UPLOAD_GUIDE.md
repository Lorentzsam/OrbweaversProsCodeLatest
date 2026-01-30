# 如何将代码上传到 VEX V5 机器人

## 前置要求

1. **安装 PROS CLI**
   - 下载并安装 PROS: https://pros.cs.purdue.edu/v5/getting-started/
   - 确保 `pros` 命令在终端中可用

2. **连接机器人**
   - 使用 USB 线将 V5 控制器连接到电脑
   - 或者通过无线连接（需要先配对）

## 方法 1: 使用 PROS CLI（推荐）

### 步骤 1: 打开终端
在项目根目录打开终端（`OrbweaversProsCodeLatest-main` 文件夹）

### 步骤 2: 编译代码
```bash
pros make
```
或者使用 Makefile：
```bash
make
```

### 步骤 3: 上传到机器人
```bash
pros upload
```

如果使用无线连接，需要指定端口：
```bash
pros upload --port <端口号>
```

### 步骤 4: 查看上传状态
上传成功后，机器人会自动重启并运行新代码。

## 方法 2: 使用 Makefile 直接编译和上传

### 编译
```bash
make
```

### 上传（需要先编译）
```bash
make upload
```

## 方法 3: 使用 PROS 编辑器

1. 打开 PROS 编辑器
2. 打开项目文件夹
3. 点击 "Build" 按钮编译
4. 点击 "Upload" 按钮上传

## 常见问题

### 找不到设备
- 检查 USB 连接
- 确认 V5 控制器已开机
- 尝试重新插拔 USB 线

### 编译错误
- 检查代码语法
- 确保所有依赖库已正确安装
- 查看错误信息并修复

### 上传失败
- 确保控制器处于可上传模式（不是比赛模式）
- 尝试重启控制器
- 检查 USB 线是否正常工作

## 验证上传

上传成功后：
1. 控制器屏幕会显示 "READY"
2. 可以测试手柄控制功能
3. 检查 LCD 屏幕显示是否正常

## 快速命令总结

```bash
# 编译
pros make

# 上传
pros upload

# 编译并上传（一步完成）
pros make && pros upload

# 清理编译文件
pros clean
```
