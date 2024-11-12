#include "Vector.h"
using namespace std;

// test
void testPushBack() {
    Vector<int> v1;
    v1.push_back(1);
    v1.push_back(2);
    v1.push_back(3);
    assert(v1.size() == 3);
    assert(v1[0] == 1);
    assert(v1[1] == 2);
    assert(v1[2] == 3);
    std::cout << "testPushBack passed.\n";
}

void testErase() {
    Vector<int> v1;
    v1.push_front(5);
    v1.push_front(4);
    v1.push_front(3);
    v1.push_front(2);
    v1.push_front(1);
    v1.erase(1, 3);  // Removes elements at indices [1, 3), which are 2 and 3
    assert(v1.size() == 3);
    assert(v1[0] == 1);
    assert(v1[1] == 4);
    assert(v1[2] == 5);
    std::cout << "testErase passed.\n";
}

void testDelete() {
    Vector<int> v1;
    v1.push_front(4);
    v1.push_front(2);
    v1.push_front(3);
    v1.push_front(2);
    v1.push_front(1);
    v1.Delete(2);  // Deletes the first occurrence of 2
    assert(v1.size() == 4);
    assert(v1[0] == 1);
    assert(v1[1] == 3);
    assert(v1[2] == 2);
    assert(v1[3] == 4);
    std::cout << "testDelete passed.\n";
}

void testSize() {
    Vector<int> v1;
    assert(v1.size() == 0);
    v1.push_back(10);
    assert(v1.size() == 1);
    v1.push_back(20);
    v1.push_back(30);
    assert(v1.size() == 3);
    std::cout << "testSize passed.\n";
}

void testAccessOperator() {
    Vector<int> v1;
    v1.push_front(40);
    v1.push_front(30);
    v1.push_front(20);
    v1.push_front(10);
    assert(v1[0] == 10);
    assert(v1[1] == 20);
    assert(v1[2] == 30);
    assert(v1[3] == 40);
    v1[0] = 100; // Test element assignment
    assert(v1[0] == 100);
    std::cout << "testAccessOperator passed.\n";
}

int main() {
    testPushBack();
    testErase();
    testDelete();
    testSize();
    testAccessOperator();

    std::cout << "All tests passed.\n";
    return 0;
}

