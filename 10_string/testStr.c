#include "String.h"
#include "../lib/unity.h"
#include <assert.h>

void setUp(void) {
    // set stuff up here
}

void tearDown(void) {
    // clean stuff up here
}

// Helper function to assert String content
void AssertStringEquals(const char *expected, const String *actual) {
    TEST_ASSERT_NOT_NULL(actual);
    TEST_ASSERT_NOT_NULL(actual->str);
    TEST_ASSERT_EQUAL_STRING(expected, actual->str);
    TEST_ASSERT_EQUAL(strlen(expected), actual->length);
}

// Test cases

void test_begin_ShouldReturnPointerToFirstCharacter(void) {
    String *str = CreateString("Hello");
    char first_char = begin(str);

    TEST_ASSERT_NOT_NULL(&first_char);
    TEST_ASSERT_EQUAL_CHAR('H', first_char);

    RemoveString(&str);
}

void test_end_ShouldReturnPointerToNullTerminator(void) {
    String *str = CreateString("World");
    char null_terminator = end(str);

    TEST_ASSERT_NOT_NULL(&null_terminator);
    TEST_ASSERT_EQUAL_CHAR('\0', null_terminator);
    TEST_ASSERT_EQUAL_PTR(str->str[str->length], null_terminator);

    RemoveString(&str);
}

void test_insert_ShouldAddCharacterAtSpecifiedPosition(void) {
    String *str = CreateString("Hell");
    insert(str, str->length, 'o');

    AssertStringEquals("Hello", str);

    RemoveString(&str);
}

void test_insert_ShouldReturnErrorForInvalidPosition(void) {
    String *str = CreateString("Test");
    insert(str, 5, 'A'); // pos: 0~str->lenght-1

    AssertStringEquals("Test", str); // Ensure the string is unchanged

    RemoveString(&str);
}

void test_insert_ShouldHandleEmptyString(void) {
    String *str = CreateString("");
    insert(str, 0, 'A');

    AssertStringEquals("A", str);

    RemoveString(&str);
}

// Erase tests
void test_erase_ShouldRemoveCharactersFromPosition(void) {
    String *str = CreateString("Hello, World!");
    erase(str, 5, 12); // Remove ", World"
    AssertStringEquals("Hello!", str);
    RemoveString(&str);
}

void test_erase_ShouldHandleOutOfRange(void) {
    String *str = CreateString("Test");
    erase(str, 10, 5); // Invalid position
    AssertStringEquals("Test", str);
    RemoveString(&str);
}

// Substring tests
void test_substr_ShouldExtractSubstring(void) {
    String *str = CreateString("Hello, World!");
    String *sub = substr(str, 7, 5); // Extract "World"
    AssertStringEquals("World", sub);
    RemoveString(&sub);
    RemoveString(&str);
}

void test_substr_ShouldHandleOutOfRange(void) {
    String *str = CreateString("Short");
    String *sub = substr(str, 10, 5); // Out of range, return empty String
    TEST_ASSERT_NULL(sub);
    RemoveString(&sub);
    RemoveString(&str);
}

// Append tests
void test_append_ShouldConcatenateSuffixToEnd(void) {
    String *str = CreateString("Hello");
    append(str, ", World!"); // "Hello, World!"
    AssertStringEquals("Hello, World!", str);
    RemoveString(&str);
}

void test_append_ShouldHandleEmptyString(void) {
    String *str = CreateString("");
    append(str, "Content"); // "Content"
    AssertStringEquals("Content", str);
    RemoveString(&str);
}

// Replace tests
void test_replace_ShouldReplaceSubstringWithAnother(void) {
    String *str = CreateString("Hello, World!");
    replace(str, 7, 5, "Earth"); // Replace "World" with "Earth"
    AssertStringEquals("Hello, Earth!", str);
    RemoveString(&str);
}

void test_replace_ShouldHandleOutOfRange(void) {
    String *str = CreateString("Hello");
    replace(str, 10, 3, "X"); // Invalid position
    AssertStringEquals("Hello", str);
    RemoveString(&str);
}

// Find tests
void test_find_ShouldLocateSubstring(void) {
    String *str = CreateString("Find the needle in the haystack.");
    size_t pos = find(str, "needle", _bm);
    TEST_ASSERT_EQUAL(9, pos);
    RemoveString(&str);
}

void test_find_ShouldReturnSizeTMaxForNotFound(void) {
    String *str = CreateString("No needles here.");
    size_t pos = find(str, "noodles", _bm);
    TEST_ASSERT_EQUAL(SIZE_MAX, pos); // Assume SIZE_MAX is returned for "not found"
    RemoveString(&str);
}

// Find character tests
void test_find_char_ShouldLocateCharacter(void) {
    String *str = CreateString("Search for 'e'.");
    size_t pos = find_char(str, 'e');
    TEST_ASSERT_EQUAL(1, pos);
    RemoveString(&str);
}

void test_find_char_ShouldReturnSizeTMaxForNotFound(void) {
    String *str = CreateString("No 'i' here.");
    size_t pos = find_char(str, 'x');
    TEST_ASSERT_EQUAL(SIZE_MAX, pos);
    RemoveString(&str);
}

// appendString tests
void test_appendString_ShouldConcatenateTwoStrings(void) {
    String *str1 = CreateString("Hello");
    String *str2 = CreateString(", World!");
    appendString(str1, str2);
    AssertStringEquals("Hello, World!", str1);
    RemoveString(&str2);
    RemoveString(&str1);
}

void test_appendString_ShouldHandleEmptyStrings(void) {
    String *str1 = CreateString("Hello");
    String *str2 = CreateString("");
    appendString(str1, str2);
    AssertStringEquals("Hello", str1);

    appendString(str2, str1);
    AssertStringEquals("Hello", str2);

    RemoveString(&str2);
    RemoveString(&str1);
}

// push_back tests
void test_push_back_ShouldAddCharacterToEnd(void) {
    String *str = CreateString("Push");
    push_back(str, '_');
    AssertStringEquals("Push_", str);
    RemoveString(&str);
}

void test_push_back_ShouldHandleEmptyString(void) {
    String *str = CreateString("");
    push_back(str, 'A');
    AssertStringEquals("A", str);
    RemoveString(&str);
}

// pop_back tests
void test_pop_back_ShouldRemoveAndReturnLastCharacter(void) {
    String *str = CreateString("Pop");
    char last_char = pop_back(str); // Remove 'p'
    TEST_ASSERT_EQUAL('p', last_char);
    AssertStringEquals("Po", str);
    RemoveString(&str);
}

void test_pop_back_ShouldHandleSingleCharacterString(void) {
    String *str = CreateString("A");
    char last_char = pop_back(str); // Remove 'A'
    TEST_ASSERT_EQUAL('A', last_char);
    AssertStringEquals("", str);
    RemoveString(&str);
}

void test_pop_back_ShouldHandleEmptyStringGracefully(void) {
    String *str = CreateString("");
    char last_char = pop_back(str); // Removing from an empty string
    TEST_ASSERT_EQUAL('\0', last_char); // Assume '\0' is returned for empty strings
    AssertStringEquals("", str);
    RemoveString(&str);
}

// length tests
void test_length_ShouldReturnCorrectLength(void) {
    String *str = CreateString("Length Test");
    size_t len = length(str);
    TEST_ASSERT_EQUAL(11, len);
    RemoveString(&str);
}

void test_length_ShouldReturnZeroForEmptyString(void) {
    String *str = CreateString("");
    size_t len = length(str);
    TEST_ASSERT_EQUAL(0, len);
    RemoveString(&str);
}

int main() {
    // Test CreateString
    String *str1 = CreateString("Hello, World!");
    assert(strcmp(str1->str, "Hello, World!") == 0);
    
    // Modify and test again
    clear(str1);
    str1->str = strdup("Hello, C Language!");
    assert(strcmp(str1->str, "Hello, C Language!") == 0);
    
    // Edge case: Empty string
    String *str2 = CreateString("");
    assert(strcmp(str2->str, "") == 0);


    // Test RemoveString
    RemoveString(&str1);
    RemoveString(&str2);

    printf("All tests passed.\n");

    // test
    UNITY_BEGIN();

    RUN_TEST(test_begin_ShouldReturnPointerToFirstCharacter);
    RUN_TEST(test_end_ShouldReturnPointerToNullTerminator);
    RUN_TEST(test_insert_ShouldAddCharacterAtSpecifiedPosition);
    RUN_TEST(test_insert_ShouldReturnErrorForInvalidPosition);
    RUN_TEST(test_insert_ShouldHandleEmptyString);

    // Erase
    RUN_TEST(test_erase_ShouldRemoveCharactersFromPosition);
    RUN_TEST(test_erase_ShouldHandleOutOfRange);

    // Substring
    RUN_TEST(test_substr_ShouldExtractSubstring);
    RUN_TEST(test_substr_ShouldHandleOutOfRange);

    // Append
    RUN_TEST(test_append_ShouldConcatenateSuffixToEnd);
    RUN_TEST(test_append_ShouldHandleEmptyString);

    // Replace
    RUN_TEST(test_replace_ShouldReplaceSubstringWithAnother);
    RUN_TEST(test_replace_ShouldHandleOutOfRange);

    // Find
    RUN_TEST(test_find_ShouldLocateSubstring);
    RUN_TEST(test_find_ShouldReturnSizeTMaxForNotFound);

    // Find character
    RUN_TEST(test_find_char_ShouldLocateCharacter);
    RUN_TEST(test_find_char_ShouldReturnSizeTMaxForNotFound);
    
    // appendString
    RUN_TEST(test_appendString_ShouldConcatenateTwoStrings);
    RUN_TEST(test_appendString_ShouldHandleEmptyStrings);

    // push_back
    RUN_TEST(test_push_back_ShouldAddCharacterToEnd);
    RUN_TEST(test_push_back_ShouldHandleEmptyString);

    // pop_back
    RUN_TEST(test_pop_back_ShouldRemoveAndReturnLastCharacter);
    RUN_TEST(test_pop_back_ShouldHandleSingleCharacterString);
    RUN_TEST(test_pop_back_ShouldHandleEmptyStringGracefully);

    // length
    RUN_TEST(test_length_ShouldReturnCorrectLength);
    RUN_TEST(test_length_ShouldReturnZeroForEmptyString);

    return UNITY_END();

    return 0;
}
