#include <iostream>
using namespace std;

// LinkedList version
class Node{
    private:
        int data;
        Node *next;
    public:
        Node() : data(0), next(nullptr){};
        Node(int a) : data(a), next(nullptr){};

        friend class Stack;
};

class Stack{
    private:
        Node *top;
        int size = 0;
    public:
        Stack() : top(nullptr){};
        
        bool isEmpty() {return top == nullptr;};

        int Top() {
            if(isEmpty()){
                cout << "Nothing on Top!" << endl;
                return -1;
            } else{
                return top -> data;
            }
        };

        int getSize() {return size;};

        void listStack(){
            Node* current = top;

            cout << "top -> ";
            while(current != nullptr){
                cout << current -> data << " ";
                current = current -> next;
            }
            cout << "\n";
        };

        int Pop(){
            Node *current = top;
            int value;

            if(isEmpty()){
                cout << "Nothing can Pop!" << endl;
                return -1;
            } else{
                value = top -> data;
                top = top -> next; 
                size--;
                delete current;
                return value;
            }
        };

        void Push(int data){
            Node *node = new Node(data);

            node -> next = top;
            top = node;
            size++;
        };

        void Clear() {
            Node *current = top;

            while (current != nullptr) {
                top = top->next;
                delete current;
                current = top;
            }

            if (isEmpty()) {
                size = 0;
                cout << "Emptylist" << endl;
            } else {
                cout << "Clear() is not working" << endl;
            }
        };
};


int main(){
    Stack a1;
    a1.Pop();
    a1.Push(11);
    cout << a1.Top() << endl;
    a1.Push(42);
    cout << a1.getSize() << endl;
    a1.listStack();
    cout << a1.isEmpty() << endl;
    cout << a1.Pop() << endl;
    cout << a1.Top() << endl;
    cout << a1.getSize() << endl;
    a1.listStack();
    cout << a1.Pop() << endl;
    a1.Push(13);
    a1.Push(25);
    a1.listStack();
    a1.Clear();
    a1.listStack();
    a1.Clear();
}
