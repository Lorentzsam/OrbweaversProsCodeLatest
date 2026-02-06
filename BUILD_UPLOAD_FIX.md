# Build 和 Upload 都失败的解决方案

## 问题诊断

Build 和 Upload 都失败，可能的原因：

1. **项目配置问题**
2. **PROS Editor 设置问题**
3. **代码问题（虽然 linter 没报错）**
4. **模板路径问题**

## 解决方案

### 方案 1：检查 PROS Editor 项目配置

1. **重新打开项目**：
   - 关闭 PROS Editor
   - 重新打开 PROS Editor
   - File → Open Project
   - 选择项目文件夹

2. **检查项目设置**：
   - 确保项目类型是 "V5"
   - 确保内核版本正确（4.2.1）

3. **检查模板**：
   - 确保 LemLib 模板已安装
   - 确保 kernel 模板已安装

### 方案 2：使用简化测试代码

我已经创建了 `main_test.cpp`，这是一个最简单的测试程序。

**步骤**：
1. 备份当前的 `main.cpp`：
   ```bash
   cp src/main.cpp src/main_backup.cpp
   ```

2. 使用测试代码：
   ```bash
   cp src/main_test.cpp src/main.cpp
   ```

3. 在 PROS Editor 中尝试 Build

4. 如果测试代码能编译，说明问题在代码的某个部分

5. 恢复原代码：
   ```bash
   cp src/main_backup.cpp src/main.cpp
   ```

### 方案 3：检查项目路径问题

`project.pros` 文件中可能有其他用户的路径：

```json
"location": "/Users/mohottala/Library/Application Support/PROS/templates/..."
```

这可能导致问题。

**解决方法**：
1. 让 PROS Editor 重新检测模板
2. 或者手动更新路径

### 方案 4：清理并重新构建

1. **清理项目**：
   - 在 PROS Editor 中：Build → Clean
   - 或者删除 `bin/` 文件夹

2. **重新构建**：
   - Build → Build Project

### 方案 5：检查 PROS Editor 版本

1. **检查版本**：
   - Help → About PROS Editor
   - 确保是最新版本

2. **重新安装**（如果必要）：
   - 卸载当前版本
   - 从官网下载最新版本
   - 重新安装

## 需要的信息

为了更准确地诊断问题，请提供：

1. **Build 错误信息**：
   - PROS Editor 底部输出窗口的完整错误信息
   - 复制所有红色错误信息

2. **Upload 错误信息**：
   - 如果 Build 成功但 Upload 失败
   - 具体的错误消息

3. **PROS Editor 信息**：
   - 版本号（Help → About）
   - 操作系统版本

4. **项目信息**：
   - 项目路径
   - 是否在其他电脑上能编译？

## 快速测试步骤

1. **测试 1：最小代码**
   - 使用 `main_test.cpp`
   - 看是否能编译

2. **测试 2：检查设备**
   - 连接 V5 控制器
   - 看 PROS Editor 是否能检测到

3. **测试 3：检查模板**
   - 确保所有模板已安装
   - 检查模板路径是否正确

## 常见错误模式

### 错误模式 1：找不到文件
```
error: 'xxx.h' file not found
```
**解决**：检查 include 路径和文件是否存在

### 错误模式 2：未定义的引用
```
undefined reference to 'xxx'
```
**解决**：检查函数定义和链接库

### 错误模式 3：模板路径错误
```
Template not found
```
**解决**：重新安装模板或更新路径

## 下一步

请尝试以下操作并告诉我结果：

1. **使用测试代码**（`main_test.cpp`）能否编译？
2. **PROS Editor 底部输出窗口的完整错误信息是什么？**
3. **PROS Editor 版本是多少？**

有了这些信息，我可以更精确地帮你解决问题。
