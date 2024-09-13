#include <iostream>
using namespace std;

class ListNode {
  private:
    int data;
    ListNode *next;

  public:
    ListNode() : data(0), next(nullptr){};
    ListNode(int a) : data(a), next(nullptr){};

    friend class CircularList;
};

class CircularList {
  private:
    ListNode *head; // data is blank, first value in head->next->data
    ListNode *rear;

  public:
    CircularList() {
        head->data = 0;
        head->next = head; // error: core dumped
        rear = head;
    };

    bool isEmpty() { return head->next == head; }

    void PrintList() {
        ListNode *current = head->next;
        while (current != head) {
            cout << current->data << " ";
            current = current->next;
        }
        cout << "\n";
    };

    void Push_front(int x) {
        ListNode *node = new ListNode(x);

        if (isEmpty()) {
            node->next = head;
            head->next = node;
            rear = node;
        } else {
            node->next = head->next;
            head->next = node;
        }
    };

    void Push_back(int x) {
        ListNode *node = new ListNode(x);

        node->next = head;
        rear->next = node;
        rear = node;
    };

    int Pop_front() {
        ListNode *node = head->next;
        int value = -1;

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

    int Pop_back() {
        ListNode *node = rear;
        ListNode *previous = head->next;
        int value = -1;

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

    void Delete(int x) {
        ListNode *previous = head;
        ListNode *current = head->next;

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
        ListNode *current = head->next;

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

    void Append(CircularList *l2) {
        while (!l2->isEmpty()) {
            this->Push_back(l2->Pop_front());
        }
    };

    void Reverse() {
        if (isEmpty() || head->next == rear) {
            return;
        } else {
            ListNode *previous = head;
            ListNode *current = head->next;
            ListNode *preceding = head->next;
            rear = head->next;

            while (current != head) {
                preceding = current->next;
                current->next = previous;
                previous = current;
                current = preceding;
            }
            current->next = previous;
        }
    };
};
int main(void) {

    CircularList list;   // 建立LinkedList的object
    CircularList list1;  // 建立LinkedList的object
    list.PrintList();    // 目前list是空的
    list.Delete(4);      // list是空的, 沒有4
    list.Push_back(5);   // list: 5
    list.Push_back(3);   // list: 5 3
    list.Push_front(9);  // list: 9 5 3
    list.PrintList();    // 印出:  9 5 3
    list.Push_back(4);   // list: 9 5 3 4
    list.Delete(9);      // list: 5 3 4
    list.PrintList();    // 印出:  5 3 4
    list.Push_front(8);  // list: 8 5 3 4
    list.PrintList();    // 印出:  8 5 3 4
    list.Reverse();      // list: 4 3 5 8
    list.PrintList();    // 印出:  4 3 5 8
    list.Clear();        // 清空list
    list.PrintList();    // 印出: List is empty.
    list.Push_back(5);   // list: 5
    list.Push_back(3);   // list: 5 3
    list.Push_back(5);   // list: 5 3 5
    list.Delete(3);      // list: 3 5
    list.PrintList();    // 印出: 5 5
    list.Pop_front();    // list: 5
    list.Pop_front();    // list:
    list.Push_front(8);  // list: 8
    list.Pop_back();     // list:
    list.Push_back(3);   // list: 3
    list.Push_front(9);  // list: 9 3
    list.PrintList();    // 印出: 9 3
    list.Clear();        // 清空list
    list.Clear();        // 清空list
    list1.Push_back(5);  // list1: 5
    list1.Push_back(3);  // list1: 5 3
    list1.Push_front(9); // list1: 9 5 3
    list.Append(&list1); // list: 9 5 3, list1:
    list.PrintList();    // 印出: 9 5 3
    list.Delete(8);      // delete unknow
    list.PrintList();    // 印出: 9 5 3
    list1.Push_front(3); // list1: 3
    list1.PrintList();   // 印出: 3
}
