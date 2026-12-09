# CryptoTools

国密算法工具集，当前实现 SM3 密码杂凑算法（GM/T 0004-2012），提供三套使用方式：

1. **手写实现**（`sm3.c` / `sm3.h`）：纯 C99，无外部依赖，支持流式计算
2. **GmSSL 库调用**（`examples/gmssl/`）：链接官方预编译库
3. **Qt GUI**（`sm3_gui/`）：图形界面，底层调用 GmSSL

## 目录结构

```
CryptoTools/
├── sm3.c / sm3.h              # 手写 SM3 实现（库）
├── examples/
│   ├── basic/main.c           # 手写实现的命令行示例
│   └── gmssl/main.c           # GmSSL 库调用示例
├── sm3_gui/                   # Qt 图形界面
│   ├── main.cpp / mainwindow.*
│   └── sm3_gui.pro            # qmake 项目文件
└── third_party/
    └── GmSSL-3.2.0-win64/     # GmSSL 3.2.0 Windows 预编译库
        ├── include/gmssl/     # 头文件
        ├── lib/               # gmssl.lib / gmssl_shared.lib / gmssl_static.lib
        └── bin/               # gmssl.dll / gmssl.exe
```

## 编译环境

- 编译器：MSYS2 UCRT64 的 GCC 16.2.0（`/ucrt64/bin/gcc.exe`）
- Qt：Qt 6.12.1（UCRT64）
- make：`/ucrt64/bin/mingw32-make.exe`

**注意**：当前 Git Bash 的 PATH 里 `/c/Strawberry/c/bin`（GCC 4.9.2）排在前面，会让 `-std=gnu++17` 等参数报错。编译前先把 UCRT64 放到 PATH 最前：

```bash
export PATH=/ucrt64/bin:$PATH
```

在 MSYS2 UCRT64 终端里操作则无此问题。

## 编译与运行

### 1. 手写实现（无外部依赖）

```bash
gcc -std=c99 -Wall -Wextra -O2 -o example_basic.exe \
    examples/basic/main.c sm3.c
./example_basic.exe
```

### 2. GmSSL 库调用示例

```bash
gcc -std=c99 -Wall -Wextra -O2 \
    -Ithird_party/GmSSL-3.2.0-win64/include \
    -o example_gmssl.exe examples/gmssl/main.c \
    third_party/GmSSL-3.2.0-win64/lib/gmssl_shared.lib
cp third_party/GmSSL-3.2.0-win64/bin/gmssl.dll .
./example_gmssl.exe
```

用动态库导入库 `gmssl_shared.lib` 链接。静态库 `gmssl_static.lib` 是 MSVC 编译的，与 GCC 运行时符号不兼容，不要用。

### 3. Qt GUI

```bash
cd sm3_gui
qmake sm3_gui.pro -o Makefile
/ucrt64/bin/mingw32-make.exe -j4
./sm3_gui.exe
```

`qmake` 已配置 `QMAKE_POST_LINK`，构建时会自动把 `gmssl.dll` 复制到输出目录。

## 测试向量

三套实现的 `SM3("abc")` 均应输出：

```
66c7f0f462eeedd9d1f2d46bdc10e4e24167c4875cf2f7a2297da02b8f4ba8e0
```

其他已验证向量：

| 输入 | SM3 摘要 |
|------|----------|
| `""` | `1ab21d8355cfa17f8e61194831e81a8f22bec8c728fefb747ed035eb5082aa2b` |
| `"abc"` | `66c7f0f462eeedd9d1f2d46bdc10e4e24167c4875cf2f7a2297da02b8f4ba8e0` |
| `"abcd" × 16` | `debe9ff92275b8a138604889c18e5a4d6fdb70e5387e5765293dcba39c0c5732` |

## API（手写实现）

```c
void sm3_init(sm3_ctx *ctx);                    /* 初始化上下文 */
void sm3_update(sm3_ctx *ctx, const void *data, size_t len);  /* 流式输入 */
void sm3_final(sm3_ctx *ctx, uint8_t digest[32]); /* 输出摘要并清理上下文 */
void sm3(const void *data, size_t len, uint8_t digest[32]);   /* 一次性计算 */
void sm3_hex(const uint8_t digest[32], char hex[65]);         /* 转十六进制字符串 */
```
