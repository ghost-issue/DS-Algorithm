#include <iostream>
using namespace std;

template <typename T>
struct ListNode {
    T data;
    ListNode *next;

    ListNode() : data(), next(nullptr){};
    ListNode(T a) : data(a), next(nullptr){};
};

template <typename T>
class LinkedList {
  private:
    ListNode<T> *first;

  public:
    LinkedList() : first(nullptr){};
    ~LinkedList(){
        Clear();
    }

    bool isEmpty() { return first == nullptr; }

    void PrintList() {
        ListNode<T> *current = first;
        while (current != nullptr) {
            cout << current->data << " ";
            current = current->next;
        }
        cout << "\n";
    };

    void PushFront(const T &x) {
        ListNode<T> *node = new ListNode<T>(x);
        node->next = first;
        first = node;
    };

    void PushBack(const T &x) {
        ListNode<T> *node = new ListNode<T>(x);
        ListNode<T> *current = first;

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

    T PopFront() {
        ListNode<T> *node = first;
        T value = -1;

        if (isEmpty()) {
            cout << "Nothing in list!" << endl;
        } else {
            value = first->data;
            first = first->next;
            delete node;
        }
        return value;
    };

    T PopBack() {
        ListNode<T> *previous = first;
        T value = -1;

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
            previous->next = nullptr; // ->next is dangling, then core dumped
        }
        return value;
    };

    void Delete(const T &x) { // modify
        ListNode<T> *previous = nullptr;
        ListNode<T> *current = first;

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
            //current = nullptr;
        } else {
            previous->next = current->next;
            delete current;
            //current = nullptr;
        }
    };
    
    void Clear() {
        ListNode<T> *current = first;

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

    void Append(LinkedList<T> *l2) {
        while (!l2->isEmpty()) {
            this->PushBack(l2->PopFront());
        }
    };

    void Reverse() {
        if (isEmpty() || first->next == nullptr) {
            return;
        } else {
            ListNode<T> *previous = nullptr;
            ListNode<T> *current = first;
            ListNode<T> *preceding = first->next;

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

    LinkedList<int> list;     // 建立LinkedList的object
    LinkedList<int> list1;    // 建立LinkedList的object
    LinkedList<char> list2;   // char LinkedList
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
    list1.PushBack(3);   // list1: 3
    list1.PrintList();    // 印出: 3
    
    list.Clear();
    list.PushBack(33);
    // Test PopBack()
    list.PopBack();
    list.PopBack();
    list.PopBack();
    cout << "After PopBack, list: ";
    list.PrintList();

    list.Clear();
    list.PushFront(33);
    // Test PopFront()
    list.PopFront();
    list.PopFront();
    list.PopFront();
    cout << "After PopFront, list: ";
    list.PrintList();

    list2.PushFront('a');
    list2.PushBack('z');
    list2.PrintList();
    list2.Delete('y');
    list2.Clear();
    list2.PushFront('e');
    list2.PushBack('f');
    list2.PushBack('g');
    list2.PrintList();
    list2.Delete('g');
    list2.Reverse();
    list2.PrintList();
}
