/**
 * @file test_blackbox.c
 * @brief Caesar Cipher - Blackbox Test Cases
 * @description Test cases based on Equivalence Partitioning and Boundary Value Analysis
 * 
 * Test Strategy:
 * - Equivalence Partitioning: uppercase letters, lowercase letters, digits, special symbols
 * - Boundary Value Analysis: letter boundaries A/W/X/Z and a/w/x/z
 */

#include <stdio.h>
#include <string.h>
#include "../unity/unity.h"
#include "../src/caesar_cipher.h"

/*=============================================================================
 * Equivalence Class Test Cases
 *============================================================================*/

/**
 * Test Case B-1: Valid uppercase letter (A-W)
 * Input: 'H'
 * Expected: 'K'
 * Reason: Verify normal uppercase letter shift
 */
void test_blackbox_uppercase_valid(void)
{
    TEST_ASSERT_EQUAL_CHAR('K', encrypt_char('H'));
}

/**
 * Test Case B-2: Valid lowercase letter (a-w)
 * Input: 'm'
 * Expected: 'p'
 * Reason: Verify normal lowercase letter shift
 */
void test_blackbox_lowercase_valid(void)
{
    TEST_ASSERT_EQUAL_CHAR('p', encrypt_char('m'));
}

/**
 * Test Case B-3: Digit characters
 * Input: "123"
 * Expected: "123"
 * Reason: Verify non-letter characters unchanged
 */
void test_blackbox_digits(void)
{
    char output[10];
    encrypt_string("123", output);
    TEST_ASSERT_EQUAL_STRING("123", output);
}

/**
 * Test Case B-4: Special symbols
 * Input: "# @"
 * Expected: "# @"
 * Reason: Verify symbols and spaces unchanged
 */
void test_blackbox_special_symbols(void)
{
    char output[10];
    encrypt_string("# @", output);
    TEST_ASSERT_EQUAL_STRING("# @", output);
}

/*=============================================================================
 * Boundary Value Test Cases
 *============================================================================*/

/**
 * Test Case B-5: Uppercase boundary - 'A'
 * Input: 'A'
 * Expected: 'D'
 * Reason: Left boundary of [A,W] range
 */
void test_blackbox_boundary_uppercase_A(void)
{
    TEST_ASSERT_EQUAL_CHAR('D', encrypt_char('A'));
}

/**
 * Test Case B-6: Uppercase boundary - 'W'
 * Input: 'W'
 * Expected: 'Z'
 * Reason: Right boundary of [A,W] range
 */
void test_blackbox_boundary_uppercase_W(void)
{
    TEST_ASSERT_EQUAL_CHAR('Z', encrypt_char('W'));
}

/**
 * Test Case B-7: Uppercase wrap boundary - 'X'
 * Input: 'X'
 * Expected: 'A'
 * Reason: Left boundary of [X,Z] wrap range
 */
void test_blackbox_boundary_uppercase_X(void)
{
    TEST_ASSERT_EQUAL_CHAR('A', encrypt_char('X'));
}

/**
 * Test Case B-8: Uppercase wrap boundary - 'Z'
 * Input: 'Z'
 * Expected: 'C'
 * Reason: Right boundary of [X,Z] wrap range
 */
void test_blackbox_boundary_uppercase_Z(void)
{
    TEST_ASSERT_EQUAL_CHAR('C', encrypt_char('Z'));
}

/**
 * Test Case B-9: Lowercase boundary - 'a'
 * Input: 'a'
 * Expected: 'd'
 * Reason: Left boundary of [a,w] range
 */
void test_blackbox_boundary_lowercase_a(void)
{
    TEST_ASSERT_EQUAL_CHAR('d', encrypt_char('a'));
}

/**
 * Test Case B-10: Lowercase boundary - 'w'
 * Input: 'w'
 * Expected: 'z'
 * Reason: Right boundary of [a,w] range
 */
void test_blackbox_boundary_lowercase_w(void)
{
    TEST_ASSERT_EQUAL_CHAR('z', encrypt_char('w'));
}

/**
 * Test Case B-11: Lowercase wrap boundary - 'x'
 * Input: 'x'
 * Expected: 'a'
 * Reason: Left boundary of [x,z] wrap range
 */
void test_blackbox_boundary_lowercase_x(void)
{
    TEST_ASSERT_EQUAL_CHAR('a', encrypt_char('x'));
}

/**
 * Test Case B-12: Lowercase wrap boundary - 'z'
 * Input: 'z'
 * Expected: 'c'
 * Reason: Right boundary of [x,z] wrap range
 */
void test_blackbox_boundary_lowercase_z(void)
{
    TEST_ASSERT_EQUAL_CHAR('c', encrypt_char('z'));
}

/*=============================================================================
 * Main Test Runner - Blackbox Tests
 *============================================================================*/
int main(void)
{
    int result;
    
    UNITY_BEGIN();
    
    printf("\n===== Blackbox Test: Equivalence Class =====\n");
    RUN_TEST(test_blackbox_uppercase_valid);
    RUN_TEST(test_blackbox_lowercase_valid);
    RUN_TEST(test_blackbox_digits);
    RUN_TEST(test_blackbox_special_symbols);
    
    printf("\n===== Blackbox Test: Boundary Value =====\n");
    RUN_TEST(test_blackbox_boundary_uppercase_A);
    RUN_TEST(test_blackbox_boundary_uppercase_W);
    RUN_TEST(test_blackbox_boundary_uppercase_X);
    RUN_TEST(test_blackbox_boundary_uppercase_Z);
    RUN_TEST(test_blackbox_boundary_lowercase_a);
    RUN_TEST(test_blackbox_boundary_lowercase_w);
    RUN_TEST(test_blackbox_boundary_lowercase_x);
    RUN_TEST(test_blackbox_boundary_lowercase_z);
    
    result = UNITY_END();
    
    printf("\nPress Enter to exit...");
    getchar();
    
    return result;
}
