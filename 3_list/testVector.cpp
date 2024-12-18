#include "Vector.h"
#include <cstdio>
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
void testReserveAndCapacity() {
    Vector<int> v1;
    v1.reserve(10);
    assert(v1.capacity() >= 50);
    std::cout << "testReserveAndCapacity passed.\n";
}

void testClear() {
    Vector<int> v1;
    v1.push_back(1);
    v1.push_back(2);
    v1.push_back(3);
    v1.clear();
    assert(v1.size() == 0);
    std::cout << "testClear passed.\n";
}

void testSort() {
    Vector<int> v1;
    v1.push_back(3);
    v1.push_back(1);
    v1.push_back(2);
    v1.sort();
    v1.printvec();
    assert(v1[0] == 1);
    assert(v1[1] == 2);
    assert(v1[2] == 3);
    std::cout << "testSort passed.\n";
}

void testFind() {
    Vector<int> v1;
    v1.push_back(3);
    v1.push_back(2);
    v1.push_back(1);
    assert(v1.find(2) == 1);
    assert(v1.find(4) == -1);
    std::cout << "testFind passed.\n";
}

void testSearch() {
    Vector<int> v1;
    v1.push_back(3);
    v1.push_back(1);
    v1.push_back(2);
    v1.push_back(3);
    v1.push_back(5);
    v1.push_back(6);
    v1.sort();  // Ensure it's sorted
    assert(v1.search(3) == 2);
    //assert(v1.search(4) == 3);  // Expected to stop at index 3 where 4 could fit
    std::cout << "testSearch passed.\n";
}

void testInsert() {
    Vector<int> v;
    v.push_back(1);
    v.push_back(3);
    v.insert(1, 2);  // Insert 2 at index 1
    assert(v[0] == 1);
    assert(v[1] == 2);
    assert(v[2] == 3);
    std::cout << "testInsert passed.\n";
}

void testEraseA() {
    Vector<int> v;
    v.push_back(1);
    v.push_back(2);
    v.push_back(3);
    v.erase(1);  // Remove element at index 1
    assert(v[0] == 1);
    assert(v[1] == 3);
    assert(v.size() == 2);
    std::cout << "testErase passed.\n";
}

void testPopBack() {
    Vector<int> v;
    v.push_back(1);
    v.push_back(2);
    v.push_back(3);
    int last = v.pop_back();
    assert(last == 3);
    assert(v.size() == 2);
    std::cout << "testPopBack passed.\n";
}

void testPopFront() {
    Vector<int> v;
    v.push_back(1);
    v.push_back(2);
    v.push_back(3);
    int first = v.pop_front();
    assert(first == 1);
    assert(v.size() == 2);
    std::cout << "testPopFront passed.\n";
}

void testAppend() {
    Vector<int> v1;
    Vector<int> v2;
    v1.push_back(1);
    v1.push_back(2);
    v2.push_back(3);
    v2.push_back(4);
    v1.append(v2);
    assert(v1.size() == 4);
    assert(v1[0] == 1);
    assert(v1[1] == 2);
    assert(v1[2] == 3);
    assert(v1[3] == 4);
    assert(v2.size() == 2);
    std::cout << "testAppend passed.\n";
}

int main() {
    testPushBack();
    testErase();
    testEraseA();
    testDelete();
    testSize();
    testAccessOperator();
    testReserveAndCapacity();
    testClear();
    testSort();
    testFind();
    testSearch();
    testInsert();
    testPopBack();
    testPopFront();
    testAppend();

    std::cout << "All tests passed.\n";
    return 0;
}

