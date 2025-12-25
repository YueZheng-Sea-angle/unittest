/**
 * @file test_whitebox.c
 * @brief Caesar Cipher - Whitebox Test Cases
 * @description Test cases based on Logic Coverage (Decision/Condition Coverage)
 * 
 * Core logic has two decision points:
 * Decision 1: if(c>='A'&&c<='W'||c>='a'&&c<='w')
 * Decision 2: else if(c>='X'&&c<='Z'||c>='x'&&c<='z')
 * 
 * Decision 1 contains four atomic conditions:
 * T1: c >= 'A'
 * T2: c <= 'W'
 * T3: c >= 'a'
 * T4: c <= 'w'
 * Logic: (T1 AND T2) OR (T3 AND T4)
 * 
 * Test Strategy: Decision/Condition Coverage
 */

#include <stdio.h>
#include <string.h>
#include "../unity/unity.h"
#include "../src/caesar_cipher.h"

/*=============================================================================
 * Whitebox Test Cases - Decision + Condition Coverage
 *============================================================================*/

/**
 * Test Case W-1: Input 'B'
 * Hit condition: T1 AND T2 is TRUE, Decision 1 is TRUE
 * Expected: 'E'
 * Coverage: Statement coverage, Decision 1 TRUE path
 * 
 * Analysis:
 * - T1 (c >= 'A'): 'B' >= 'A' = TRUE
 * - T2 (c <= 'W'): 'B' <= 'W' = TRUE
 * - T3 (c >= 'a'): 'B' >= 'a' = FALSE
 * - T4 (c <= 'w'): 'B' <= 'w' = TRUE
 * - (T1 AND T2) = TRUE, Decision 1 = TRUE, enter first branch
 */
void test_whitebox_W1_uppercase_B(void)
{
    char result = encrypt_char('B');
    TEST_ASSERT_EQUAL_CHAR('E', result);
}

/**
 * Test Case W-2: Input 'd'
 * Hit condition: T3 AND T4 is TRUE, Decision 1 is TRUE
 * Expected: 'g'
 * Coverage: Condition coverage (lowercase path)
 * 
 * Analysis:
 * - T1 (c >= 'A'): 'd' >= 'A' = TRUE
 * - T2 (c <= 'W'): 'd' <= 'W' = FALSE
 * - T3 (c >= 'a'): 'd' >= 'a' = TRUE
 * - T4 (c <= 'w'): 'd' <= 'w' = TRUE
 * - (T1 AND T2) = FALSE, (T3 AND T4) = TRUE, Decision 1 = TRUE
 */
void test_whitebox_W2_lowercase_d(void)
{
    char result = encrypt_char('d');
    TEST_ASSERT_EQUAL_CHAR('g', result);
}

/**
 * Test Case W-3: Input 'Y'
 * Hit condition: Decision 1 FALSE, Decision 2 uppercase wrap TRUE
 * Expected: 'B'
 * Coverage: Decision coverage (enter branch 2)
 * 
 * Analysis:
 * - Decision 1: 'Y' not in [A,W] or [a,w], FALSE
 * - Decision 2: 'Y' in [X,Z], TRUE
 * - Enter second branch, perform wrap encryption
 */
void test_whitebox_W3_uppercase_Y(void)
{
    char result = encrypt_char('Y');
    TEST_ASSERT_EQUAL_CHAR('B', result);
}

/**
 * Test Case W-4: Input 'y'
 * Hit condition: Decision 1 FALSE, Decision 2 lowercase wrap TRUE
 * Expected: 'b'
 * Coverage: Condition coverage (lowercase wrap path)
 * 
 * Analysis:
 * - Decision 1: 'y' not in [A,W] or [a,w], FALSE
 * - Decision 2: 'y' in [x,z], TRUE
 * - Enter second branch, perform wrap encryption
 */
void test_whitebox_W4_lowercase_y(void)
{
    char result = encrypt_char('y');
    TEST_ASSERT_EQUAL_CHAR('b', result);
}

/**
 * Test Case W-5: Input '[' (ASCII 91)
 * Hit condition: Character between uppercase and lowercase letters
 * Expected: '[' (unchanged)
 * Coverage: Boundary path coverage (all decisions FALSE)
 * 
 * Analysis:
 * - '[' ASCII is 91, between 'Z'(90) and 'a'(97)
 * - Decision 1: FALSE (not in [A,W] or [a,w])
 * - Decision 2: FALSE (not in [X,Z] or [x,z])
 * - Enter default path, character unchanged
 */
void test_whitebox_W5_bracket(void)
{
    char result = encrypt_char('[');
    TEST_ASSERT_EQUAL_CHAR('[', result);
}

/**
 * Test Case W-6: Input '8'
 * Hit condition: Non-letter character
 * Expected: '8' (unchanged)
 * Coverage: Decision coverage (default path)
 * 
 * Analysis:
 * - '8' ASCII is 56, less than 'A'(65)
 * - Decision 1: FALSE
 * - Decision 2: FALSE
 * - Enter default path, character unchanged
 */
void test_whitebox_W6_digit_8(void)
{
    char result = encrypt_char('8');
    TEST_ASSERT_EQUAL_CHAR('8', result);
}

/*=============================================================================
 * Additional Condition Combination Tests - Complete Condition Coverage
 *============================================================================*/

/**
 * Supplementary test: Make T1 FALSE
 * Input: '@' (ASCII 64, less than 'A')
 * Expected: '@' (unchanged)
 */
void test_whitebox_condition_T1_false(void)
{
    char result = encrypt_char('@');
    TEST_ASSERT_EQUAL_CHAR('@', result);
}

/**
 * Supplementary test: Make T2 FALSE but T1 TRUE
 * Input: 'X' (greater than 'W')
 * Expected: 'A' (wrap)
 */
void test_whitebox_condition_T2_false_T1_true(void)
{
    char result = encrypt_char('X');
    TEST_ASSERT_EQUAL_CHAR('A', result);
}

/**
 * Supplementary test: Make T4 FALSE but T3 TRUE
 * Input: 'x' (greater than 'w')
 * Expected: 'a' (wrap)
 */
void test_whitebox_condition_T4_false_T3_true(void)
{
    char result = encrypt_char('x');
    TEST_ASSERT_EQUAL_CHAR('a', result);
}

/*=============================================================================
 * Path Coverage Tests - Ensure All Execution Paths Tested
 *============================================================================*/

/**
 * Path 1: Decision 1 TRUE -> c = c + 3
 */
void test_whitebox_path1(void)
{
    /* Uppercase path */
    TEST_ASSERT_EQUAL_CHAR('F', encrypt_char('C'));
    /* Lowercase path */
    TEST_ASSERT_EQUAL_CHAR('h', encrypt_char('e'));
}

/**
 * Path 2: Decision 1 FALSE, Decision 2 TRUE -> c = (c + 3) - 26
 */
void test_whitebox_path2(void)
{
    /* Uppercase wrap */
    TEST_ASSERT_EQUAL_CHAR('A', encrypt_char('X'));
    TEST_ASSERT_EQUAL_CHAR('B', encrypt_char('Y'));
    TEST_ASSERT_EQUAL_CHAR('C', encrypt_char('Z'));
    /* Lowercase wrap */
    TEST_ASSERT_EQUAL_CHAR('a', encrypt_char('x'));
    TEST_ASSERT_EQUAL_CHAR('b', encrypt_char('y'));
    TEST_ASSERT_EQUAL_CHAR('c', encrypt_char('z'));
}

/**
 * Path 3: Decision 1 FALSE, Decision 2 FALSE -> character unchanged
 */
void test_whitebox_path3(void)
{
    TEST_ASSERT_EQUAL_CHAR(' ', encrypt_char(' '));
    TEST_ASSERT_EQUAL_CHAR('!', encrypt_char('!'));
    TEST_ASSERT_EQUAL_CHAR('0', encrypt_char('0'));
    TEST_ASSERT_EQUAL_CHAR('{', encrypt_char('{'));
}

/*=============================================================================
 * Main Test Runner - Whitebox Tests
 *============================================================================*/
int main(void)
{
    int result;
    
    UNITY_BEGIN();
    
    printf("\n===== Whitebox Test: Decision-Condition Coverage =====\n");
    RUN_TEST(test_whitebox_W1_uppercase_B);
    RUN_TEST(test_whitebox_W2_lowercase_d);
    RUN_TEST(test_whitebox_W3_uppercase_Y);
    RUN_TEST(test_whitebox_W4_lowercase_y);
    RUN_TEST(test_whitebox_W5_bracket);
    RUN_TEST(test_whitebox_W6_digit_8);
    
    printf("\n===== Whitebox Test: Supplementary Condition Coverage =====\n");
    RUN_TEST(test_whitebox_condition_T1_false);
    RUN_TEST(test_whitebox_condition_T2_false_T1_true);
    RUN_TEST(test_whitebox_condition_T4_false_T3_true);
    
    printf("\n===== Whitebox Test: Path Coverage =====\n");
    RUN_TEST(test_whitebox_path1);
    RUN_TEST(test_whitebox_path2);
    RUN_TEST(test_whitebox_path3);
    
    result = UNITY_END();
    
    printf("\nPress Enter to exit...");
    getchar();
    
    return result;
}
