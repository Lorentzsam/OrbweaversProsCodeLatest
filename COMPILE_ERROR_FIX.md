# 编译错误修复指南

## 错误信息

```
ERROR - pros.cli.build:make - Failed to make project: Exit Code 2
cannot find -lstdc++: No such file or directory
```

## 问题原因

**工具链不完整**：Homebrew 安装的 `arm-none-eabi-gcc` 缺少 C++ 标准库（libstdc++）

- ✅ 代码本身没有问题（语法正确）
- ❌ 工具链缺少必要的库文件
- ❌ 链接器无法找到 `libstdc++`

## 解决方案

### ✅ 方案 1：使用 PROS Editor（强烈推荐）

**这是最简单可靠的方法**

1. **打开 PROS Editor**
   - 如果还没安装，从 https://pros.cs.purdue.edu/v5/getting-started/ 下载

2. **打开项目**
   - File → Open Project
   - 选择项目文件夹：`/Users/sam/Downloads/OrbweaversProsCodeLatest-main`

3. **编译**
   - 点击 **Build** 按钮（或按 `Cmd+B`）
   - PROS Editor 使用自己的完整工具链，应该可以成功编译

4. **上传**
   - 连接 V5 控制器（USB）
   - 点击 **Upload** 按钮（或按 `Cmd+U`）

**为什么有效**：
- PROS Editor 自带完整的工具链
- 包含所有必要的库文件
- 无需手动配置

---

### ❌ 方案 2：修复命令行工具链（复杂，不推荐）

需要安装完整的 ARM 工具链，包括 newlib 标准库。这很复杂，不推荐。

---

## 验证步骤

### 如果使用 PROS Editor：

1. **检查编译输出**
   - 底部输出窗口应显示 "Build succeeded"
   - 如果有错误，会显示具体错误信息

2. **检查生成的文件**
   - 编译成功后，`bin/` 文件夹应该有 `.bin` 文件
   - 这些文件可以上传到机器人

3. **上传测试**
   - 连接控制器
   - 点击 Upload
   - 应该可以成功上传

---

## 常见问题

### Q: 为什么命令行编译失败？
**A**: Homebrew 的工具链不完整，缺少 C++ 标准库。这是已知问题。

### Q: PROS Editor 也会失败吗？
**A**: 通常不会。PROS Editor 使用自己的完整工具链。

### Q: 可以修复命令行工具链吗？
**A**: 理论上可以，但很复杂。建议使用 PROS Editor。

### Q: 代码有问题吗？
**A**: 代码本身没有问题。这是工具链配置问题。

---

## 推荐工作流程

1. **开发代码**：在 Cursor/VS Code 中编辑（语法检查、自动补全）
2. **编译上传**：在 PROS Editor 中完成（使用完整工具链）
3. **测试调试**：在机器人上测试

这样可以：
- ✅ 享受现代编辑器的功能
- ✅ 避免工具链问题
- ✅ 专注于代码开发

---

## 下一步

1. **打开 PROS Editor**
2. **打开项目**
3. **点击 Build**
4. **如果成功，点击 Upload**
5. **如果失败，查看错误信息并告诉我**

---

## 如果 PROS Editor 也失败

如果 PROS Editor 编译也失败，请提供：
1. PROS Editor 底部输出窗口的完整错误信息
2. 是在 Build 还是 Upload 步骤失败
3. 错误发生的具体操作

这样我可以帮你进一步诊断问题。
