/**
 * @file main.c
 * @brief 凯撒密码加密主程序
 * @description 从键盘读取英文句子并进行加密输出
 */

#include <stdio.h>
#include "caesar_cipher.h"

int main()
{
    char c;
    
    printf("please input a string:");
    
    while ((c = getchar()) != '\n')
    {
        /* 调用加密函数处理每个字符 */
        c = encrypt_char(c);
        printf("%c", c);
    }
    
    printf("\n");
    return 0;
}

