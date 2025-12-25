# 凯撒密码加密程序 - 单元测试项目

## 项目简介

本项目实现了凯撒密码加密功能，并包含完整的单元测试套件。

### 加密规则
- 英文字母：用其在26字母中的后三个字母代替
- 其他字符：保持不变

### 示例
```
输入: Hello World! XYZ
输出: Khoor Zruog! ABC
```

## 项目结构

```
UnitTest/
├── src/
│   ├── caesar_cipher.h    # 加密函数头文件
│   ├── caesar_cipher.c    # 加密函数实现
│   └── main.c             # 主程序（交互式）
├── test/
│   ├── test_blackbox.c    # 黑盒测试（等价类+边界值）
│   └── test_whitebox.c    # 白盒测试（逻辑覆盖）
├── unity/
│   ├── unity.h            # Unity测试框架
│   └── unity.c
├── docs/
│   └── 测试计划.md         # 测试计划文档
├── build.bat              # 测试构建脚本
├── build_main.bat         # 主程序构建脚本
└── README.md              # 本文件
```

## 环境要求

- Windows 10/11
- GCC编译器（MinGW）
- 确保 `gcc` 命令在系统PATH中

## 快速开始

### 1. 编译并运行测试

```batch
# 编译测试
build.bat

# 运行黑盒测试
build\test_blackbox.exe

# 运行白盒测试
build\test_whitebox.exe

# 或者一键编译并运行
build.bat run
```

### 2. 编译并运行主程序

```batch
# 编译主程序
build_main.bat

# 运行主程序
build\caesar_cipher.exe
```

## 测试说明

### 黑盒测试（12个用例）

采用**等价类划分**和**边界值分析**方法：

| 类别 | 测试点 |
|------|--------|
| 等价类 | 大写字母(A-W)、小写字母(a-w)、数字、特殊符号 |
| 边界值 | A, W, X, Z, a, w, x, z |

### 白盒测试（12个用例）

采用**判定-条件覆盖**方法，针对代码判定逻辑：

```c
判定1: if(c>='A'&&c<='W'||c>='a'&&c<='w')
判定2: else if(c>='X'&&c<='Z'||c>='x'&&c<='z')
```

## 测试框架

本项目使用 **Unity Test Framework**：
- 开源MIT许可证
- 轻量级纯C实现
- 官网：http://www.throwtheswitch.org/unity

## 预期测试结果

```
===== 黑盒测试：等价类测试 =====
PASS: test_blackbox_uppercase_valid
PASS: test_blackbox_lowercase_valid
PASS: test_blackbox_digits
PASS: test_blackbox_special_symbols

===== 黑盒测试：边界值测试 =====
PASS: test_blackbox_boundary_uppercase_A
... (所有测试应为PASS)
-----------------------
12 Tests 0 Failures 0 Ignored
-----------------------
```

## 作者

单元测试课程作业项目

