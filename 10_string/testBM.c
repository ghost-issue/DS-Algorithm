#include "BM.h"
#include "../lib/unity.h"


void setUp(void) {
    // set stuff up here
}

void tearDown(void) {
    // clean stuff up here
}

// Test cases for checkBC
void test_checkBC_ShouldReturnIndexOfBadChar(void) {
    const char *patt = "EXAMPLE";
    const char *badchar = "A";

    size_t index = checkBC(patt, strlen(patt), badchar);
    TEST_ASSERT_EQUAL(2, index); // 'A' is at index 2 in "EXAMPLE"
}

void test_checkBC_ShouldReturnMinusOneForMissingBadChar(void) {
    const char *patt = "EXAMPLE";
    const char *badchar = "Z";

    size_t index = checkBC(patt, strlen(patt), badchar);
    TEST_ASSERT_EQUAL(SIZE_MAX, index); // 'Z' is not in "EXAMPLE"
}

void test_checkBC_ShouldHandleEmptyPattern(void) {
    const char *patt = "";
    const char *badchar = "A";

    size_t index = checkBC(patt, 0, badchar);
    TEST_ASSERT_EQUAL(SIZE_MAX, index); // Empty pattern should not match anything
}

// Test cases for BM
void test_BM_ShouldMatchAtStart(void) {
    const char *string = "hello world";
    const char *patt = "hello";

    size_t matchIndex = BM(string, patt);
    TEST_ASSERT_EQUAL(0, matchIndex); // Pattern matches at index 0
}

void test_BM_ShouldMatchInMiddle(void) {
    const char *string = "hello world";
    const char *patt = "world";

    size_t matchIndex = BM(string, patt);
    TEST_ASSERT_EQUAL(6, matchIndex); // Pattern matches at index 6
}

void test_BM_ShouldMatchAtEnd(void) {
    const char *string = "abcdabcde";
    const char *patt = "abcde";

    size_t matchIndex = BM(string, patt);
    TEST_ASSERT_EQUAL(4, matchIndex); // Pattern matches at index 4
}

void test_BM_ShouldHandleNoMatch(void) {
    const char *string = "hello world";
    const char *patt = "xyz";

    size_t matchIndex = BM(string, patt);
    TEST_ASSERT_EQUAL(SIZE_MAX, matchIndex); // SIZE_MAX indicates no match
}

void test_BM_ShouldHandleRepeatedPattern(void) {
    const char *string = "ababababab";
    const char *patt = "abab";

    size_t matchIndex = BM(string, patt);
    TEST_ASSERT_EQUAL(0, matchIndex); // Pattern matches at index 0
}

void test_BM_ShouldHandleEmptyPattern(void) {
    const char *string = "hello world";
    const char *patt = "";

    size_t matchIndex = BM(string, patt);
    TEST_ASSERT_EQUAL(0, matchIndex); // Empty pattern matches at index 0
}

void test_BM_ShouldHandleEmptyString(void) {
    const char *string = "";
    const char *patt = "hello";

    size_t matchIndex = BM(string, patt);
    TEST_ASSERT_EQUAL(SIZE_MAX, matchIndex); // No match in an empty string
}

void test_BM_ShouldHandleBothEmpty(void) {
    const char *string = "";
    const char *patt = "";

    size_t matchIndex = BM(string, patt);
    TEST_ASSERT_EQUAL(0, matchIndex); // Both empty matches at index 0
}

// Main function to run tests
int main(void) {
    printf("%ld\n", BM("GCTTCTGCTACCTTTTGCGCGCSSAADD", "CCTTTTGC"));
    UNITY_BEGIN();

    // checkBC tests
    RUN_TEST(test_checkBC_ShouldReturnIndexOfBadChar);
    RUN_TEST(test_checkBC_ShouldReturnMinusOneForMissingBadChar);
    RUN_TEST(test_checkBC_ShouldHandleEmptyPattern);

    // BM tests
    RUN_TEST(test_BM_ShouldMatchAtStart);
    RUN_TEST(test_BM_ShouldMatchInMiddle);
    RUN_TEST(test_BM_ShouldMatchAtEnd);
    RUN_TEST(test_BM_ShouldHandleNoMatch);
    RUN_TEST(test_BM_ShouldHandleRepeatedPattern);
    RUN_TEST(test_BM_ShouldHandleEmptyPattern);
    RUN_TEST(test_BM_ShouldHandleEmptyString);
    RUN_TEST(test_BM_ShouldHandleBothEmpty);

    return UNITY_END();
}

