#include <iostream>
using namespace std;

class ListNode {
  private:
    int data;
    ListNode *next;
    ListNode *prev;

  public:
    ListNode() : data(0), next(nullptr), prev(nullptr){};
    ListNode(int a) : data(a), next(nullptr), prev(nullptr){};

    friend class DoubleCircular;
};

// double circular linked list
class DoubleCircular {
  private:
    ListNode *head; // data is blank, first value in head->next->data

  public:
    DoubleCircular() {
        head->data = 0;
        head->next = head; // error: core dumped
        head->prev = head; // error: core dumped
    };

    bool isEmpty() { return head->next == head && head->prev == head; }

    void PrintList() {
        ListNode *current = head->next;
        while (current != head) {
            cout << current->data << " ";
            current = current->next;
        }
        cout << "\n";
    };

    void PrintRevList() {
        ListNode *current = head->prev;
        while (current != head) {
            cout << current->data << " ";
            current = current->prev;
        }
        cout << "\n";
    };

    void PushFront(int x) {
        ListNode *node = new ListNode(x);

        node->next = head->next;
        node->prev = head;
        head->next = node;
        node->next->prev = node;
    };

    void PushBack(int x) {
        ListNode *node = new ListNode(x);

        node->next = head;
        node->prev = head->prev;
        head->prev->next = node;
        head->prev = node;
    };

    int PopFront() {
        ListNode *node = head->next;
        int value = -1;

        if (isEmpty()) {
            cout << "Nothing can Pop!" << endl;
        } else {
            value = node->data;
            head->next = node->next;
            node->next->prev = head;
            delete node;
        }
        return value;
    };

    int PopBack() {
        ListNode *node = head->prev;
        int value = -1;

        if (isEmpty()) {
            cout << "Nothing can Pop!" << endl;
        } else {
            value = node->data;
            node->prev->next = head;
            head->prev = node->prev;
            delete node;
        }
        return value;
    };

    void Delete(int x) {
        ListNode *current = head->next;

        while (current != head && current->data != x) {
            current = current->next;
        }

        if (isEmpty()) {
            cout << "Nothing in list!" << endl;
        } else if (current == head) {
            cout << x << " is not in list" << endl;
        } else {
            current->prev->next = current->next;
            current->next->prev = current->prev;
            delete current;
        }
    };

    void Clear() {
        ListNode *current = head->next;

        while (current != head) {
            head->next = head->next->next;
            head->next->prev = head;
            delete current;
            // current = nullptr;
            current = head->next;
        }

        if (isEmpty()) {
            cout << "Emptylist" << endl;
        } else {
            cout << "Clear() is not working" << endl;
        }
    };

    void Append(DoubleCircular *l2) {
        while (!l2->isEmpty()) {
            this->PushBack(l2->PopFront());
        }
    };
    
};
int main(void) {

    DoubleCircular list;  // 建立LinkedList的object
    DoubleCircular list1; // 建立LinkedList的object
    list.PrintList();     // 目前list是空的
    list.Delete(4);       // list是空的, 沒有4
    list.PushBack(5);    // list: 5
    list.PushBack(3);    // list: 5 3
    list.PushFront(9);   // list: 9 5 3
    list.PrintList();     // 印出:  9 5 3
    list.PushBack(4);    // list: 9 5 3 4
    list.Delete(9);       // list: 5 3 4
    list.PrintList();     // 印出:  5 3 4
    list.PushFront(8);   // list: 8 5 3 4
    list.PrintList();     // 印出:  8 5 3 4
    list.PrintRevList();  // list: 4 3 5 8
    list.PrintList();     // 印出:  4 3 5 8
    list.Clear();         // 清空list
    list.PrintList();     // 印出: List is empty.
    list.PushBack(5);    // list: 5
    list.PushBack(3);    // list: 5 3
    list.PushBack(5);    // list: 5 3 5
    list.Delete(3);       // list: 3 5
    list.PrintList();     // 印出: 5 5
    list.PopBack();     // list: 5
    list.PopBack();     // list:
    list.PushFront(8);   // list: 8
    list.PopBack();      // list:
    list.PushBack(3);    // list: 3
    list.PushFront(9);   // list: 9 3
    list.PrintList();     // 印出: 9 3
    list.Clear();         // 清空list
    list.Clear();         // 清空list
    list1.PushBack(5);   // list1: 5
    list1.PushBack(3);   // list1: 5 3
    list1.PushFront(9);  // list1: 9 5 3
    list.Append(&list1);  // list: 9 5 3, list1:
    list.PrintList();     // 印出: 9 5 3
    list.Delete(8);       // delete unknow
    list.PrintList();     // 印出: 9 5 3
    list.PopBack();         // list: 9 5
    list.PopFront();        // list: 5
    list.PrintRevList();  // list: 4 3 5 8
    list1.PushFront(3);  // list1: 3
    list1.PrintList();    // 印出: 3
}
