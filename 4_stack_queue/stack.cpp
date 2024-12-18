#include <iostream>
using namespace std;

// LinkedList version
template <typename T>
class Stack{
    private:
        // Node
        struct Node{
            T data;
            Node *next;

            Node() : data(0), next(nullptr){};
            Node(T a) : data(a), next(nullptr){};
        };

        Node *top;
        int size = 0;
    public:
        Stack() : top(nullptr){};
        ~Stack() {
            Clear();
        }
        
        bool isEmpty() {return top == nullptr;};

        T Top() {
            if(isEmpty()){
                cerr << "Nothing on Top!" << endl;
                return -1;
            } else{
                return top -> data;
            }
        };

        int getSize() {return size;};

        void listStack(){
            Node *current = top;

            cout << "top -> ";
            while(current != nullptr){
                cout << current -> data << " ";
                current = current -> next;
            }
            cout << "\n";
        };

        T Pop(){
            Node *current = top;
            T value = -1;

            if(isEmpty()){
                cout << "Nothing can Pop!" << endl;
                return value;
            } else{
                value = top -> data;
                top = top -> next; 
                size--;
                delete current;
                return value;
            }
        };

        void Push(T data){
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
                cout << "Empty Stack" << endl;
            } else {
                cout << "Clear() is not working" << endl;
            }
        };
};


int main(){
    Stack<int> a1;
    Stack<char> a2;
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
    cout << a2.Top() << endl;
    a2.Push('a');
    a2.Push('b');
    a2.Push('c');
    a2.Push('d');
    a2.Push('e');
    cout << a2.Top() << endl;
}
