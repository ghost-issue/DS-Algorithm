#include <iostream>
using namespace std;

class Node {
  private:
    int data;
    Node *next;

  public:
    Node() : data(0), next(nullptr){};
    Node(int a) : data(a), next(nullptr){};

    friend class Queue;
};

// first(out) <= ... <= last(in)
class Queue {
  private:
    Node *first;
    Node *last;
    int length;

  public:
    Queue() : first(nullptr), length(0){
        last = first;
    };

    bool isEmpty() { return first == nullptr; };

    int getLength(){
        return length;
    };

    int getHead(){
        if(isEmpty()){
            cout << "No head in Queue!" << endl;
            return -1;
        } else{
            return first->data;
        }
    };

    void PrintQueue() {
        Node *current = last;

        cout << "in -> ";
        while (current != nullptr) {
            cout << current->data << " ";
            current = current->next;
        }
        cout << "(first)"<< "\n";
    };

    void Enqueue(int x) {
        Node *node = new Node(x);
        node->next = last;
        last = node;

        if(isEmpty()){
            first = last;
        }
        length++;
    };

    int Dequeue() {
        Node *previous = last;
        int value = -1;

        if (isEmpty()) {
            cout << "Nothing can dequeue!" << endl;
        } else if(previous->next == nullptr){
            value = first->data;
            first = nullptr;
            last = first;
            length--;
            delete previous;
        } else {
            while (previous->next != first) {
                previous = previous->next;
            }
            value = first->data;
            first = previous;
            length--;
            delete previous->next;
            previous->next = nullptr; // must nead, because nullptr is end
        }
        return value;
    };

    void Clear() {
        Node *current = last;

        while (current != nullptr) {
            last = last->next;
            delete current;
            current = last;
        }
        first = last;

        if (isEmpty()) {
            length = 0;
            cout << "Emptylist" << endl;
        } else {
            cout << "Clear() is not working" << endl;
        }
    };

};
int main(void) {

    Queue q;     // 建立Queue的object
    Queue q1;    // 建立Queue的object
    q.PrintQueue();    // 目前list是空的

    // Test isEmpty() on an empty queue
    cout << "Queue is empty: " << (q.isEmpty() ? "True" : "False") << endl;

    // Test Enqueue()
    q.Enqueue(10);
    q.Enqueue(20);
    q.Enqueue(30);
    cout << "After Enqueue, Queue: ";
    q.PrintQueue();  // Assuming a PrintQueue() method to print the queue

    // Test getLength()
    cout << "Length of Queue: " << q.getLength() << endl;

    // Test getHead()
    cout << "Head of Queue: " << q.getHead() << endl;

    // Test Dequeue()
    q.Dequeue();
    cout << "After Dequeue, Queue: ";
    q.PrintQueue();

    // Test Clear()
    q.Clear();
    cout << "After Clear, Queue is empty: " << (q.isEmpty() ? "True" : "False") << endl;
}
