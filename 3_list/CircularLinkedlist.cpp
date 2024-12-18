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
class CircularList{
  private:
    ListNode<T> *head; // data is blank, first value in head->next->data
    ListNode<T> *rear;

  public:
    CircularList() {
        head = new ListNode<T>();
        head->next = head; // error: core dumped
        rear = head;
    };
    ~CircularList() {
        Clear();
        rear = nullptr;
        delete head;
    };

    bool isEmpty() { return head->next == head; }

    void PrintList() {
        ListNode<T> *current = head->next;
        while (current != head) {
            cout << current->data << " ";
            current = current->next;
        }
        cout << "\n";
    };

    void PushFront(const T &x) {
        ListNode<T> *node = new ListNode<T>(x);

        if (isEmpty()) {
            node->next = head;
            head->next = node;
            rear = node;
        } else {
            node->next = head->next;
            head->next = node;
        }
    };

    void PushBack(const T &x) {
        ListNode<T> *node = new ListNode<T>(x);

        node->next = head;
        rear->next = node;
        rear = node;
    };

    T PopFront() {
        ListNode<T> *node = head->next;
        T value = -1;

        if (isEmpty()) {
            cout << "Nothing can Pop!" << endl;
        } else if (node == rear) {
            value = node->data;
            head->next = head;
            rear = head;
            delete node;
        } else {
            value = node->data;
            head->next = node->next;
            delete node;
        }
        return value;
    };

    T PopBack() {
        ListNode<T> *node = rear;
        ListNode<T> *previous = head->next;
        T value = -1;

        if (isEmpty()) {
            cout << "Nothing can Pop!" << endl;
        } else {
            value = node->data;

            while (previous->next != rear) {
                previous = previous->next;
            }
            previous->next = head;
            rear = previous;
            delete node;
        }
        return value;
    };

    void Delete(const T &x) {
        ListNode<T> *previous = head;
        ListNode<T> *current = head->next;

        while (current != head && current->data != x) {
            previous = current;
            current = current->next;
        }

        if (isEmpty()) {
            cout << "Nothing in list!" << endl;
        } else if (current == head) {
            cout << x << " is not in list" << endl;
        } else if (current == rear) {
            previous->next = current->next;
            rear = previous;
            delete current;
        } else {
            previous->next = current->next;
            delete current;
        }
    };

    void Clear() {
        ListNode<T> *current = head->next;

        while (current != head) {
            head->next = head->next->next;
            delete current;
            // current = nullptr;
            current = head->next;
        }
        rear = head;

        if (isEmpty()) {
            cout << "Emptylist" << endl;
        } else {
            cout << "Clear() is not working" << endl;
        }
    };

    void Append(CircularList<T> *l2) {
        while (!l2->isEmpty()) {
            this->PushBack(l2->PopFront());
        }
    };

    void Reverse() {
        if (isEmpty() || head->next == rear) {
            return;
        } else {
            ListNode<T> *previous = head;
            ListNode<T> *current = head->next;
            ListNode<T> *preceding = nullptr;
            rear = head->next;

            // end with previous == head and current == head->next
            while (preceding != rear) {
                preceding = current->next;
                current->next = previous;
                previous = current;
                current = preceding;
            }
        }
    };
};
int main(void) {

    CircularList<int> list;   // 建立LinkedList的object
    CircularList<int> list1;  // 建立LinkedList的object
    CircularList<char> list2;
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
    list.PrintList();    // 印出: 5 5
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
    list1.PushBack(3); // list1: 3
    list1.PrintList();   // 印出: 3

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
