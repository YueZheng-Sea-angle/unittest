/* ==========================================
    Unity Project - A Test Framework for C
    Copyright (c) 2007-2021 Mike Karlesky, Mark VanderVoord, Greg Williams
    [Released under MIT License. Please refer to license.txt for details]
========================================== */

#ifndef UNITY_FRAMEWORK_H
#define UNITY_FRAMEWORK_H
#define UNITY

#include <stddef.h>

/* Unity版本信息 */
#define UNITY_VERSION_MAJOR    2
#define UNITY_VERSION_MINOR    5
#define UNITY_VERSION_BUILD    2
#define UNITY_VERSION          ((UNITY_VERSION_MAJOR << 16) | (UNITY_VERSION_MINOR << 8) | UNITY_VERSION_BUILD)

/*-------------------------------------------------------
 * 基本类型定义
 *-------------------------------------------------------*/
typedef signed   int   UNITY_INT;
typedef unsigned int   UNITY_UINT;
typedef void (*UnityTestFunction)(void);

/*-------------------------------------------------------
 * 内部状态结构体
 *-------------------------------------------------------*/
typedef struct UNITY_STORAGE_T
{
    const char* TestFile;
    const char* CurrentTestName;
    UNITY_UINT CurrentTestLineNumber;
    UNITY_UINT NumberOfTests;
    UNITY_UINT TestFailures;
    UNITY_UINT TestIgnores;
    UNITY_UINT CurrentTestFailed;
    UNITY_UINT CurrentTestIgnored;
} UNITY_STORAGE_T;

extern UNITY_STORAGE_T Unity;

/*-------------------------------------------------------
 * 测试执行宏
 *-------------------------------------------------------*/
#define TEST_PROTECT() 1
#define TEST_ABORT() return

/* 运行测试 */
#define RUN_TEST(func) \
    Unity.CurrentTestName = #func; \
    Unity.CurrentTestLineNumber = __LINE__; \
    Unity.NumberOfTests++; \
    Unity.CurrentTestFailed = 0; \
    Unity.CurrentTestIgnored = 0; \
    func(); \
    if (Unity.CurrentTestFailed) { \
        Unity.TestFailures++; \
        printf("FAIL: %s (line %d)\n", #func, Unity.CurrentTestLineNumber); \
    } else if (Unity.CurrentTestIgnored) { \
        Unity.TestIgnores++; \
        printf("IGNORE: %s\n", #func); \
    } else { \
        printf("PASS: %s\n", #func); \
    }

/*-------------------------------------------------------
 * 断言宏
 *-------------------------------------------------------*/

/* 基本相等断言 */
#define TEST_ASSERT_EQUAL_INT(expected, actual) \
    if ((expected) != (actual)) { \
        printf("  Expected %d Was %d\n", (int)(expected), (int)(actual)); \
        Unity.CurrentTestFailed = 1; \
    }

#define TEST_ASSERT_EQUAL(expected, actual) \
    TEST_ASSERT_EQUAL_INT(expected, actual)

/* 字符相等断言 */
#define TEST_ASSERT_EQUAL_CHAR(expected, actual) \
    if ((expected) != (actual)) { \
        printf("  Expected '%c' Was '%c'\n", (char)(expected), (char)(actual)); \
        Unity.CurrentTestFailed = 1; \
    }

/* 字符串相等断言 */
#define TEST_ASSERT_EQUAL_STRING(expected, actual) \
    if (strcmp((expected), (actual)) != 0) { \
        printf("  Expected \"%s\" Was \"%s\"\n", (expected), (actual)); \
        Unity.CurrentTestFailed = 1; \
    }

/* 布尔断言 */
#define TEST_ASSERT_TRUE(condition) \
    if (!(condition)) { \
        printf("  Expected TRUE Was FALSE\n"); \
        Unity.CurrentTestFailed = 1; \
    }

#define TEST_ASSERT_FALSE(condition) \
    if (condition) { \
        printf("  Expected FALSE Was TRUE\n"); \
        Unity.CurrentTestFailed = 1; \
    }

/* 忽略测试 */
#define TEST_IGNORE() \
    Unity.CurrentTestIgnored = 1; \
    printf("  Test Ignored\n"); \
    return

/* 强制失败 */
#define TEST_FAIL() \
    Unity.CurrentTestFailed = 1; \
    printf("  Test Failed\n")

#define TEST_FAIL_MESSAGE(msg) \
    Unity.CurrentTestFailed = 1; \
    printf("  %s\n", msg)

/*-------------------------------------------------------
 * 初始化和结束宏
 *-------------------------------------------------------*/
#define UNITY_BEGIN() \
    Unity.NumberOfTests = 0; \
    Unity.TestFailures = 0; \
    Unity.TestIgnores = 0; \
    printf("\n-----------------------\n"); \
    printf("Unity Test Results\n"); \
    printf("-----------------------\n")

#define UNITY_END() \
    printf("-----------------------\n"); \
    printf("%d Tests %d Failures %d Ignored\n", \
           Unity.NumberOfTests, Unity.TestFailures, Unity.TestIgnores); \
    printf("-----------------------\n"); \
    (Unity.TestFailures == 0 ? 0 : 1)

#endif /* UNITY_FRAMEWORK_H */

