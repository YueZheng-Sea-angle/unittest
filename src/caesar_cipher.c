/**
 * @file caesar_cipher.c
 * @brief 凯撒密码加密模块实现
 */

#include "caesar_cipher.h"
#include <string.h>

/**
 * 对单个字符进行凯撒加密
 * 加密方法：英文字母用其后三个字母代替，其他字符不变
 */
char encrypt_char(char c)
{
    /* 判定1: 检查是否为A-W或a-w范围内的字母 */
    if (c >= 'A' && c <= 'W' || c >= 'a' && c <= 'w')
    {
        c = c + 3;  /* 直接位移3位 */
    }
    /* 判定2: 检查是否为X-Z或x-z范围内的字母（需要绕回） */
    else if (c >= 'X' && c <= 'Z' || c >= 'x' && c <= 'z')
    {
        c = (c + 3) - 26;  /* 位移后减26实现绕回 */
    }
    /* 其他字符不变 */
    
    return c;
}

/**
 * 对字符串进行凯撒加密
 */
void encrypt_string(const char* input, char* output)
{
    size_t len = strlen(input);
    size_t i;
    
    for (i = 0; i < len; i++)
    {
        output[i] = encrypt_char(input[i]);
    }
    output[len] = '\0';
}

