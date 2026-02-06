# ARM GNU Toolchain 安装指南 (gcc-arm-none-eabi)

使用 **官方 ARM GNU Toolchain** 可以修复命令行编译错误 `cannot find -lstdc++`。官方工具链包含完整的 newlib 标准库（含 libstdc++）。

## 命名说明

- **gcc-arm-none-eabi-X-20XX-qX-update**：旧版命名（如 10-2020-q4-update）
- **arm-gnu-toolchain-15.2.Rel1-darwin-arm64-arm-none-eabi**：当前命名
- 目标：**arm-none-eabi**（AArch32 bare-metal），用于 VEX V5

## macOS (Apple Silicon) 安装

### 方法 1：下载 .pkg 安装包（推荐）

1. **打开下载页**  
   https://developer.arm.com/downloads/-/arm-gnu-toolchain-downloads

2. **选择版本**  
   - 找到 **Version 15.2.Rel1**（或最新）
   - 展开 **macOS (Apple silicon) hosted cross toolchains**

3. **下载 AArch32 bare-metal (arm-none-eabi)**  
   - 选 **.pkg**：`arm-gnu-toolchain-15.2.Rel1-darwin-arm64-arm-none-eabi.pkg`  
   - 或 **.tar.xz**：`arm-gnu-toolchain-15.2.Rel1-darwin-arm64-arm-none-eabi.tar.xz`

4. **安装**  
   - **.pkg**：双击安装，按提示完成；安装程序会询问是否加入 PATH，选“是”。  
   - **.tar.xz**：解压到目录，例如：
     ```bash
     tar xJf arm-gnu-toolchain-15.2.Rel1-darwin-arm64-arm-none-eabi.tar.xz -C ~/tools
     ```
     然后把 `~/tools/arm-gnu-toolchain-15.2.Rel1-darwin-arm64-arm-none-eabi/bin` 加入 PATH。

### 方法 2：使用 .tar.xz 并配置 PATH

```bash
# 1. 下载后解压（例如到用户目录）
cd ~
tar xJf ~/Downloads/arm-gnu-toolchain-15.2.Rel1-darwin-arm64-arm-none-eabi.tar.xz

# 2. 把 bin 加入 PATH（写入 ~/.zshrc）
echo 'export PATH="$HOME/arm-gnu-toolchain-15.2.Rel1-darwin-arm64-arm-none-eabi/bin:$PATH"' >> ~/.zshrc
source ~/.zshrc

# 3. 验证（应显示 ARM 官方版本，且含 libstdc++）
arm-none-eabi-gcc --version
```

## 让 PROS 使用官方工具链

安装后，若系统里还有 Homebrew 的 `arm-none-eabi-gcc`，需要保证 **先** 使用官方工具链：

1. **检查当前用的是哪个**  
   ```bash
   which arm-none-eabi-gcc
   arm-none-eabi-gcc --version
   ```
   - 若路径在 `/usr/local` 或 `/opt/homebrew`，多半是 Homebrew，没有完整 libstdc++。  
   - 若路径在 `arm-gnu-toolchain-*` 或 `/Applications/ARM/*`，则是官方工具链。

2. **确保官方工具链优先**  
   - 用 .pkg 安装时若选了“加入 PATH”，通常已在前面。  
   - 用 .tar.xz 时，在 `~/.zshrc` 里把官方工具链的 `bin` 放在 PATH **最前面**，例如：
     ```bash
     export PATH="$HOME/arm-gnu-toolchain-15.2.Rel1-darwin-arm64-arm-none-eabi/bin:$PATH"
     ```

3. **可选：卸载 Homebrew 版本**  
   ```bash
   brew uninstall arm-none-eabi-gcc
   ```
   这样就不会和官方工具链冲突。

## 验证是否包含 libstdc++

```bash
# 查看编译器搜索路径
arm-none-eabi-gcc -print-search-dirs

# 查找 libstdc++（官方工具链应能找到）
find $(arm-none-eabi-gcc -print-search-dirs | grep "libraries:" | cut -d= -f2 | tr ':' ' ') -name "libstdc++*" 2>/dev/null
```

若能找到 `libstdc++.a` 或类似文件，说明工具链完整，可以再试：

```bash
cd /Users/sam/Downloads/OrbweaversProsCodeLatest-main
pros make
```

## 若仍用 Homebrew

Homebrew 的 `arm-none-eabi-gcc` **不包含** newlib/libstdc++，因此会出现 `cannot find -lstdc++`。要解决命令行编译，请按上面步骤改用 **官方 ARM GNU Toolchain**，不要依赖 Homebrew 的 arm-none-eabi 包。

## 参考

- ARM GNU Toolchain 下载：https://developer.arm.com/downloads/-/arm-gnu-toolchain-downloads  
- 旧版命名（如 10-2020-q4-update）：https://developer.arm.com/downloads/-/gnu-rm  
