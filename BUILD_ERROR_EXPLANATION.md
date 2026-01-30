# Why Build and Upload Failed - 编译失败原因分析

## 错误信息

```
/opt/homebrew/opt/arm-none-eabi-binutils/bin/arm-none-eabi-ld: cannot find -lstdc++: No such file or directory
```

## 根本原因

**问题**：Homebrew 安装的 `arm-none-eabi-gcc` 工具链**不完整**，缺少 C++ 标准库（libstdc++）。

### 详细说明：

1. **链接器需要 `-lstdc++`**：
   - 你的代码是 C++（`main.cpp`），需要链接 C++ 标准库
   - Makefile 中的链接标志包含 `-lstdc++`（见 `common.mk` 第37行）

2. **Homebrew 工具链的局限性**：
   - Homebrew 的 `arm-none-eabi-gcc` 只包含编译器本身
   - **不包含** newlib 标准库（包括 libstdc++）
   - 标准库目录 `/opt/homebrew/Cellar/arm-none-eabi-gcc/15.2.0/arm-none-eabi/lib/` **不存在**

3. **PROS 项目的要求**：
   - PROS 需要完整的 ARM 交叉编译工具链
   - 包括：编译器、链接器、**标准库**（newlib）

## 解决方案

### 方案 1：使用 PROS Editor（推荐，最简单）⭐

PROS Editor 自带完整的工具链，无需手动配置：

1. **下载 PROS Editor**：
   - https://pros.cs.purdue.edu/v5/getting-started/
   - 选择 macOS 版本下载

2. **安装并打开项目**：
   - 打开 PROS Editor
   - File → Open Project → 选择项目文件夹

3. **编译和上传**：
   - 点击 "Build" 按钮（或 Cmd+B）
   - 点击 "Upload" 按钮（或 Cmd+U）

**优点**：一键解决，无需配置

---

### 方案 2：安装完整的工具链（命令行）

需要安装 newlib 标准库。但 Homebrew 没有现成的包，需要：

1. **从源码编译 newlib**（复杂，不推荐）
2. **使用 PROS 官方工具链**（如果可用）

---

### 方案 3：使用预编译的工具链

下载 ARM 官方或第三方提供的完整工具链：

1. **ARM GNU Toolchain**：
   - https://developer.arm.com/downloads/-/arm-gnu-toolchain-downloads
   - 下载 "AArch32 bare-metal target (arm-none-eabi)" 版本
   - 解压并配置 PATH

2. **配置环境变量**：
   ```bash
   export PATH="/path/to/arm-none-eabi-gcc/bin:$PATH"
   ```

---

## 为什么 Homebrew 的工具链不完整？

- Homebrew 的 `arm-none-eabi-gcc` 公式只包含编译器
- 标准库（newlib）需要单独安装，但 Homebrew 没有提供
- PROS 项目需要完整的工具链才能编译

## 推荐做法

**使用 PROS Editor** - 这是最简单、最可靠的方法：
- ✅ 自带完整工具链
- ✅ 图形界面，易于使用
- ✅ 自动处理所有依赖
- ✅ 一键编译和上传

## 快速检查

如果你想验证工具链是否完整，运行：

```bash
# 检查编译器
arm-none-eabi-gcc --version

# 检查标准库是否存在（应该失败）
find /opt/homebrew -name "libstdc++.a" 2>/dev/null
```

如果找不到 `libstdc++.a`，说明工具链不完整。
