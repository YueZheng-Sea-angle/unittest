@echo off
REM ============================================
REM 编译主程序（交互式加密程序）
REM ============================================

echo 编译凯撒密码加密主程序...

if not exist build mkdir build

gcc -o build\caesar_cipher.exe src\main.c src\caesar_cipher.c -I src

if errorlevel 1 (
    echo 错误：编译失败！
    exit /b 1
)

echo 编译成功！
echo 运行命令：build\caesar_cipher.exe

