#include <iostream>
using namespace std;

template <typename T>
struct ListNode {
    T data;
    ListNode *next;
    ListNode *prev;

    ListNode() : data(), next(nullptr), prev(nullptr){};
    ListNode(T a) : data(a), next(nullptr), prev(nullptr){};
};

// double circular linked list
template <typename T>
class DoubleCircular {
  private:
    ListNode<T> *head; // data is blank, first value in head->next->data

  public:
    DoubleCircular() {
        head = new ListNode<T>(); // without this line, then core dumped
        head->next = head; 
        head->prev = head; 
    };
    ~DoubleCircular(){
        Clear();
        head->next = nullptr;
        head->prev = nullptr;
        delete head;
    }

    bool isEmpty() { return head->next == head && head->prev == head; }

    void PrintList() {
        ListNode<T> *current = head->next;
        while (current != head) {
            cout << current->data << " ";
            current = current->next;
        }
        cout << "\n";
    };

    void PrintRevList() {
        ListNode<T> *current = head->prev;
        while (current != head) {
            cout << current->data << " ";
            current = current->prev;
        }
        cout << "\n";
    };

    void PushFront(const T &x) {
        ListNode<T> *node = new ListNode<T>(x);

        node->next = head->next;
        node->prev = head;
        head->next = node;
        node->next->prev = node;
    };

    void PushBack(const T &x) {
        ListNode<T> *node = new ListNode<T>(x);

        node->next = head;
        node->prev = head->prev;
        head->prev->next = node;
        head->prev = node;
    };

    T PopFront() {
        ListNode<T> *node = head->next;
        T value = -1;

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

    T PopBack() {
        ListNode<T> *node = head->prev;
        T value = -1;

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

    void Delete(const T &x) {
        ListNode<T> *current = head->next;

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
        ListNode<T> *current = head->next;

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

    void Append(DoubleCircular<T> *l2) {
        while (!l2->isEmpty()) {
            this->PushBack(l2->PopFront());
        }
    };
    
};
int main(void) {

    DoubleCircular<int> list;  // 建立LinkedList的object
    DoubleCircular<int> list1; // 建立LinkedList的object
    DoubleCircular<char> list2;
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
    list.PrintList();     // 印出:  8 5 3 4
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
    list.PushFront(3);    // list: 3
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
    
    list.Clear();
    list.PushBack(33);
    // Test PopBack()
    list.PopBack();
    list.PopBack();
    list.PopBack();
    cout << "After PopBack, list: ";
    list.PrintList();
    list.PrintRevList();

    list.Clear();
    list.PushFront(33);
    // Test PopFront()
    list.PopFront();
    list.PopFront();
    list.PopFront();
    cout << "After PopFront, list: ";
    list.PrintList();
    list.PrintRevList();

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
    list2.PrintRevList();
    list2.PrintList();
}
