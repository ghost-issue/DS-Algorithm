#include <iostream>
using namespace std;

class ListNode {
  private:
    int data;
    ListNode *next;

  public:
    ListNode() : data(0), next(nullptr){};
    ListNode(int a) : data(a), next(nullptr){};

    friend class LinkedList;
};

class LinkedList {
  private:
    ListNode *first;

  public:
    LinkedList() : first(nullptr){};

    bool isEmpty() { return first == nullptr; }

    void PrintList() {
        ListNode *current = first;
        while (current != nullptr) {
            cout << current->data << " ";
            current = current->next;
        }
        cout << "\n";
    };

    void PushFront(int x) {
        ListNode *node = new ListNode(x);
        node->next = first;
        first = node;
    };

    void PushBack(int x) {
        ListNode *node = new ListNode(x);
        ListNode *current = first;

        if (isEmpty()) {
            node->next = first;
            first = node;
        } else {
            while (current->next != nullptr) {
                current = current->next;
            }
            current->next = node;
        }
    };

    int PopFront() {
        ListNode *node = first;
        int value = -1;

        if (isEmpty()) {
            cout << "Nothing in list!" << endl;
        } else {
            value = first->data;
            first = first->next;
            delete node;
        }
        return value;
    };

    int PopBack() {
        ListNode *previous = first;
        int value = -1;

        if (isEmpty()) {
            cout << "Nothing in list!" << endl;
        } else if (first->next == nullptr) {
            value = first->data;
            delete first;
            first = nullptr;
        } else {
            while (previous->next->next != nullptr) {
                previous = previous->next;
            }
            value = previous->next->data;
            delete previous->next;
            previous->next = nullptr; // ->next is missing, then core dumped
        }
        return value;
    };

    void Delete(int x) { // modify
        ListNode *previous = nullptr;
        ListNode *current = first;

        while (current != nullptr && current->data != x) {
            previous = current;
            current = current->next;
        }

        if (isEmpty()) {
            cout << "Nothing can delete!" << endl;
        } else if (current == nullptr) {
            cout << x << " is not in list" << endl; 
        } else if (current == first) {
            first = current->next;
            delete current;
            current = nullptr;
        } else {
            previous->next = current->next;
            delete current;
            current = nullptr;
        }
    };
    
    void Clear() {
        ListNode *current = first;

        while (current != nullptr) {
            first = first->next;
            delete current;
            current = first;
        }

        if (isEmpty()) {
            cout << "Emptylist" << endl;
        } else {
            cout << "Clear() is not working" << endl;
        }
    };

    void Append(LinkedList *l2) {
        while (!l2->isEmpty()) {
            this->PushBack(l2->PopFront());
        }
    };

    void Reverse() {
        if (isEmpty() || first->next == nullptr) {
            return;
        } else {
            ListNode *previous = nullptr;
            ListNode *current = first;
            ListNode *preceding = nullptr;

            while (current != nullptr) {
                preceding = current->next;
                current->next = previous;
                previous = current;
                current = preceding;
            }
            first = previous;
        }
    };
};
int main(void) {

    LinkedList list;     // 建立LinkedList的object
    LinkedList list1;    // 建立LinkedList的object
    list.PrintList();    // 目前list是空的
    list.Delete(4);      // list是空的, 沒有4
    list.PushBack(5);   // list: 5
    list.PushBack(3);   // list: 5 3
    list.PushFront(9);  // list: 9 5 3
    list.PrintList();    // 印出:  9 5 3
    list.PushBack(4);   // list: 9 5 3 4
    list.Delete(9);      // list: 5 3 4
    list.PrintList();    // 印出:  5 3 4
    list.PushFront(8);  // list: 8 5 3 4
    list.PrintList();    // 印出:  8 5 3 4
    list.Reverse();      // list: 4 3 5 8
    list.PrintList();    // 印出:  4 3 5 8
    list.Clear();        // 清空list
    list.PrintList();    // 印出: List is empty.
    list.PushBack(5);   // list: 5
    list.PushBack(3);   // list: 5 3
    list.PushBack(5);   // list: 5 3 5
    list.Delete(3);      // list: 3 5
    list.PrintList();    // 印出:  3 5
    list.PopFront();    // list: 5
    list.PopFront();    // list:
    list.PushFront(8);  // list: 8
    list.PopBack();     // list:
    list.PushBack(3);   // list: 3
    list.PushFront(9);  // list: 9 3
    list.PrintList();    // 印出: 9 3
    list.Clear();        // 清空list
    list.Clear();        // 清空list
    list1.PushBack(5);  // list1: 5
    list1.PushBack(3);  // list1: 5 3
    list1.PushFront(9); // list1: 9 5 3
    list.Append(&list1); // list: 9 5 3, list1:
    list.PrintList();    // 印出: 9 5 3
    list.Delete(8);      // delete unknow
    list.PrintList();    // 印出: 9 5 3
    list1.PrintList();    // 印出:
}
