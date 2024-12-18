#include "CircularList.h"
#include "../lib/unity.h"
#include <stdio.h>

// Setup and teardown
CircularList *test_list = NULL;

void setUp(void) {
    init(&test_list, _int);
}

void tearDown(void) {
    destroy(&test_list);
}

// Test cases

void test_init_ShouldInitializeEmptyList(void) {
    TEST_ASSERT_NOT_NULL(test_list);
    TEST_ASSERT_NULL(test_list->head->data);
    TEST_ASSERT_EQUAL(_int, test_list->type);
}

void test_push_front_ShouldAddElementToFront(void) {
    int val = 42;
    push_front(test_list, &val, sizeof(int));

    TEST_ASSERT_NOT_NULL(test_list->head->next);
    TEST_ASSERT_EQUAL(42, *(int *)test_list->head->next->data);

}

void test_push_back_ShouldAddElementToBack(void) {
    int val1 = 10, val2 = 20;
    push_back(test_list, &val1, sizeof(int));
    push_back(test_list, &val2, sizeof(int));

    TEST_ASSERT_EQUAL(10, *(int *)test_list->head->next->data);
    TEST_ASSERT_EQUAL(20, *(int *)test_list->head->next->next->data);
}

void test_pop_front_ShouldRemoveAndReturnFrontElement(void) {
    int val1 = 10, val2 = 20;
    int *popped = NULL; //幹，又遇到optimization
    push_back(test_list, &val1, sizeof(int));
    push_back(test_list, &val2, sizeof(int));

    popped = _pop_front(int, test_list);
    TEST_ASSERT_EQUAL(10, *popped);
    free(popped);

    TEST_ASSERT_EQUAL(20, *(int *)test_list->head->next->data);
}

void test_pop_back_ShouldRemoveAndReturnLastElement(void) {
    int val1 = 10, val2 = 20;
    int *popped = NULL;
    push_back(test_list, &val1, sizeof(int));
    push_back(test_list, &val2, sizeof(int));

    popped = _pop_back(int, test_list);
    TEST_ASSERT_EQUAL(20, *popped);
    free(popped);

    TEST_ASSERT_EQUAL(10, *(int *)test_list->head->next->data);
}

void test_empty_ShouldReturnTrueForEmptyList(void) {
    int val = 42;
    TEST_ASSERT_TRUE(empty(test_list));
    push_back(test_list, &val, sizeof(int));
    TEST_ASSERT_FALSE(empty(test_list));
}

void test_clear_ShouldEmptyTheList(void) {
    int val1 = 10, val2 = 20;
    push_back(test_list, &val1, sizeof(int));
    push_back(test_list, &val2, sizeof(int));

    clear(test_list);

    TEST_ASSERT_TRUE(empty(test_list));
}

void test_append_ShouldCombineTwoLists(void) {
    CircularList *list2 = NULL;
    init(&list2, _int);

    int val1 = 10, val2 = 20, val3 = 40, val4 = 30;
    push_back(test_list, &val1, sizeof(int));
    push_back(test_list, &val2, sizeof(int));
    push_back(list2, &val3, sizeof(int));
    push_front(list2 , &val4, sizeof(int));

    append(test_list, list2);

    TEST_ASSERT_EQUAL(10, *(int *)test_list->head->next->data);
    TEST_ASSERT_EQUAL(20, *(int *)test_list->head->next->next->data);
    TEST_ASSERT_EQUAL(30, *(int *)test_list->head->next->next->next->data);
    TEST_ASSERT_EQUAL(40, *(int *)test_list->head->next->next->next->next->data);

    destroy(&list2);
}

void test_reverse_ShouldReverseListOrder(void) {
    int val1 = 10, val2 = 20, val3 = 30;
    push_back(test_list, &val1, sizeof(int));
    push_back(test_list, &val2, sizeof(int));
    push_back(test_list, &val3, sizeof(int));

    reverse(test_list);

    TEST_ASSERT_EQUAL(30, *(int *)test_list->head->next->data);
    TEST_ASSERT_EQUAL(20, *(int *)test_list->head->next->next->data);
    TEST_ASSERT_EQUAL(10, *(int *)test_list->head->next->next->next->data);
}

void test_delete_ShouldRemoveSpecificElement(void) {
    int val1 = 10, val2 = 20, val3 = 30;
    push_back(test_list, &val1, sizeof(int));
    push_back(test_list, &val2, sizeof(int));
    push_back(test_list, &val3, sizeof(int));

    Delete(test_list, &val2);

    TEST_ASSERT_EQUAL(10, *(int *)test_list->head->next->data);
    TEST_ASSERT_EQUAL(30, *(int *)test_list->head->next->next->data);
}

// Main function
int main(void) {
    UNITY_BEGIN();

    RUN_TEST(test_init_ShouldInitializeEmptyList);
    RUN_TEST(test_push_front_ShouldAddElementToFront);
    RUN_TEST(test_push_back_ShouldAddElementToBack);
    RUN_TEST(test_pop_front_ShouldRemoveAndReturnFrontElement);
    RUN_TEST(test_pop_back_ShouldRemoveAndReturnLastElement);
    RUN_TEST(test_empty_ShouldReturnTrueForEmptyList);
    RUN_TEST(test_clear_ShouldEmptyTheList);
    RUN_TEST(test_append_ShouldCombineTwoLists);
    RUN_TEST(test_reverse_ShouldReverseListOrder);
    RUN_TEST(test_delete_ShouldRemoveSpecificElement);

    return UNITY_END();
}
