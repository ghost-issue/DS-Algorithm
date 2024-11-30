#include "KMP.h"
#include "../lib/unity.h"

void setUp(void) {
    // set stuff up here
}

void tearDown(void) {
    // clean stuff up here
}

// Test cases for buildNext
void test_buildNext_ShouldBuildCorrectTable(void) {
    const char *patt = "ABABC";
    size_t expected[] = {0, 0, 1, 2, 0}; // Expected partial match table
    size_t *next = buildNext(patt);

    for (size_t i = 0; i < strlen(patt); ++i) {
        TEST_ASSERT_EQUAL(expected[i], next[i]);
    }

    free(next); // Free memory allocated by buildNext
}

void test_buildNext_ShouldHandleSingleCharacterPattern(void) {
    const char *patt = "A";
    size_t expected[] = {0}; // Single character has no prefix match
    size_t *next = buildNext(patt);

    TEST_ASSERT_EQUAL(expected[0], next[0]);
    free(next);
}

void test_buildNext_ShouldHandleEmptyPattern(void) {
    const char *patt = "";
    size_t *next = buildNext(patt);
    TEST_ASSERT_NULL(next); // No table for an empty pattern
}

// Test cases for KMP
void test_KMP_ShouldMatchAtStart(void) {
    const char *string = "hello world";
    const char *patt = "hello";

    size_t matchIndex = KMP(string, patt);
    TEST_ASSERT_EQUAL(0, matchIndex); // Pattern matches at index 0
}

void test_KMP_ShouldMatchInMiddle(void) {
    const char *string = "hello world";
    const char *patt = "world";

    size_t matchIndex = KMP(string, patt);
    TEST_ASSERT_EQUAL(6, matchIndex); // Pattern matches at index 6
}

void test_KMP_ShouldMatchAtEnd(void) {
    const char *string = "abcdabcde";
    const char *patt = "abcde";

    size_t matchIndex = KMP(string, patt);
    TEST_ASSERT_EQUAL(4, matchIndex); // Pattern matches at index 4
}

void test_KMP_ShouldHandleNoMatch(void) {
    const char *string = "hello world";
    const char *patt = "xyz";

    size_t matchIndex = KMP(string, patt);
    TEST_ASSERT_EQUAL(SIZE_MAX, matchIndex); // SIZE_MAX indicates no match
}

void test_KMP_ShouldHandleRepeatedPattern(void) {
    const char *string = "ababababab";
    const char *patt = "abab";

    size_t matchIndex = KMP(string, patt);
    TEST_ASSERT_EQUAL(0, matchIndex); // Pattern matches at index 0
}

void test_KMP_ShouldHandleEmptyPattern(void) {
    const char *string = "hello world";
    const char *patt = "";

    size_t matchIndex = KMP(string, patt);
    TEST_ASSERT_EQUAL(0, matchIndex); // Empty pattern matches at index 0
}

void test_KMP_ShouldHandleEmptyString(void) {
    const char *string = "";
    const char *patt = "hello";

    size_t matchIndex = KMP(string, patt);
    TEST_ASSERT_EQUAL(SIZE_MAX, matchIndex); // No match in an empty string
}

void test_KMP_ShouldHandleBothEmpty(void) {
    const char *string = "";
    const char *patt = "";

    size_t matchIndex = KMP(string, patt);
    TEST_ASSERT_EQUAL(0, matchIndex); // Both empty matches at index 0
}

// Main function to run tests
int main(void) {
    printf("%ld\n", KMP("abacadabcbb", "abc"));
    UNITY_BEGIN();

    // buildNext tests
    RUN_TEST(test_buildNext_ShouldBuildCorrectTable);
    RUN_TEST(test_buildNext_ShouldHandleSingleCharacterPattern);
    RUN_TEST(test_buildNext_ShouldHandleEmptyPattern);

    // KMP tests
    RUN_TEST(test_KMP_ShouldMatchAtStart);
    RUN_TEST(test_KMP_ShouldMatchInMiddle);
    RUN_TEST(test_KMP_ShouldMatchAtEnd);
    RUN_TEST(test_KMP_ShouldHandleNoMatch);
    RUN_TEST(test_KMP_ShouldHandleRepeatedPattern);
    RUN_TEST(test_KMP_ShouldHandleEmptyPattern);
    RUN_TEST(test_KMP_ShouldHandleEmptyString);
    RUN_TEST(test_KMP_ShouldHandleBothEmpty);

    return UNITY_END();
}

