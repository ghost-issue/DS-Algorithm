#include <iostream>
using namespace std;

// first(out) <= ... <= last(in)
template <typename T>
class Queue {
  private:
        // Node
    struct Node{
        T data;
        Node *next;

        Node() : data(0), next(nullptr){};
        Node(T a) : data(a), next(nullptr){};
    };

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

    T getHead(){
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

    void Enqueue(T x) {
        Node *node = new Node(x);
        node->next = last;
        last = node;

        if(isEmpty()){
            first = last;
        }
        length++;
    };

    T Dequeue() {
        Node *previous = last;
        T value = -1;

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

    Queue<int> q;     // 建立Queue的object
    Queue<char> q1;    // 建立Queue的object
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
    cout << q.Dequeue() << endl;
    cout << "After Dequeue, Queue: ";
    q.PrintQueue();

    // Test Clear()
    q.Clear();
    cout << "After Clear, Queue is empty: " << (q.isEmpty() ? "True" : "False") << endl;

    // Test isEmpty() on an empty queue
    cout << "Queue is empty: " << (q1.isEmpty() ? "True" : "False") << endl;

    // Test Enqueue()
    q1.Enqueue('a');
    q1.Enqueue('b');
    q1.Enqueue('a');
    cout << "After Enqueue, Queue: ";
    q1.PrintQueue();  // Assuming a PrintQueue() method to print the queue

    // Test getLength()
    cout << "Length of Queue: " << q1.getLength() << endl;

    // Test getHead()
    cout << "Head of Queue: " << q1.getHead() << endl;

    // Test Dequeue()
    cout << q1.Dequeue() << endl;
    cout << "After Dequeue, Queue: ";
    q1.PrintQueue();

    // Test Clear()
    q1.Clear();
    cout << "After Clear, Queue is empty: " << (q.isEmpty() ? "True" : "False") << endl;
}
