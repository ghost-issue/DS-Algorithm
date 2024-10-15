#include <iostream>
using namespace std;

template <typename T>
class ArrayList{
    private:
        T *array;
        int capacity;
        int length;
        void DoubleCapacity();
    public:
        ArrayList<T>() : capacity(5), length(0){
            array = new T[capacity]();
        };

        bool isEmpty();
        bool isFull();
        void PrintList();
        void PushFront(const T &x);
        void PushBack(const T &x);
        T PopFront();
        T PopBack();
        void Delete(const T &x);
        void Clear();
        void Append(ArrayList *l2);
};

// private
template <typename T>
void ArrayList<T>::DoubleCapacity(){
    T *oldArray = array;
    capacity = 2 * capacity;
    array = new T[capacity]();

    for(int i = 0; i < length; i++){
        array[i] = oldArray[i];
    }
    delete [] oldArray;
}

// public
template <typename T>
bool ArrayList<T>::isEmpty(){
    return length == 0;
}

// last one is always 0
template <typename T>
bool ArrayList<T>::isFull(){
    return length + 1 == capacity;
}

template <typename T>
void ArrayList<T>::PrintList(){
    int i = 0;

    while(i < length){
        cout << array[i] << " ";
        i++;
    }
    cout << "\n";
}

template <typename T>
void ArrayList<T>::PushFront(const T &x){
    if(isFull()){
        cout << "Double list Capacity!" << endl;
        DoubleCapacity();
    }

    int tmpLength = length;
    while(tmpLength > 0){
        array[tmpLength] = array[tmpLength - 1];
        tmpLength--;
    }
    array[0] = x;
    length++;
}

template <typename T>
void ArrayList<T>::PushBack(const T &x){
    if(isFull()){
        cout << "Double list Capacity!" << endl;
        DoubleCapacity();
    } 
    array[length] = x;
    length++;
}

template <typename T>
T ArrayList<T>::PopFront(){ //err
    T value = -1;

    if(isEmpty()){
        cout << "Nothing can Pop!" << endl;
    } else{
        int i = 0;
        value = array[0];
        while(i < length){
            array[i] = array[i+1];
            i++;
        }
        length--;
    }
    return value;
}

template <typename T>
T ArrayList<T>::PopBack(){
    T value = -1;

    if(isEmpty()){
        cout << "Nothing can Pop!" << endl;
    } else{
        value = array[length-1];
        array[length-1] = 0;
        length--;
    }
    return value;
}

template <typename T>
void ArrayList<T>::Delete(const T &x){
    int i = 0;
    while(i < length && array[i] != x){
        i++;
    }
    
    if(isEmpty()){
        cout << "EmptyList" << endl;
    } else if(i >= length){
        cout << x << " is not in list" << endl;
    } else{
        while(i < length){
            array[i] = array[i+1];
            i++;
        }
        length--;
    }
}

template <typename T>
void ArrayList<T>::Clear(){
    capacity = 5;
    length = 0;
    T *oldArray = array;
    delete [] oldArray;
    array = new T[capacity]();
}

template <typename T>
void ArrayList<T>::Append(ArrayList<T> *l2){
    int i=0;
    while(i < l2->length){
        if(isFull()){
            cout << "Double list Capacity!" << endl;
            DoubleCapacity();
        }

        array[length] = l2->array[i];
        length++;
        i++;
    }
}


int main(){
    ArrayList<int> ls1;
    ArrayList<int> ls2;
    ArrayList<char> ls3;

    // Test isEmpty() on an empty list
    cout << "ls1 is empty: " << (ls1.isEmpty() ? "True" : "False") << endl;

    // Test isFull() on a list (assuming the capacity is limited)
    cout << "ls1 is full: " << (ls1.isFull() ? "True" : "False") << endl;

    // Test PushBack()
    ls1.PushBack(10);
    ls1.PushBack(20);
    ls1.PushBack(30);
    ls1.PushBack(40);
    cout << "After PushBack, ls1: ";
    ls1.PrintList();  // Assuming PrintList() method to PrintList the list
    cout << "ls1 is full: " << (ls1.isFull() ? "True" : "False") << endl;

    // Test PushFront()
    ls1.PushFront(5);
    cout << "After PushFront, ls1: ";
    ls1.PrintList();
    cout << "ls1 is full: " << (ls1.isFull() ? "True" : "False") << endl;

    // Test PopBack()
    ls1.PopBack();
    cout << "After PopBack, ls1: ";
    ls1.PrintList();

    // Test PopFront()
    ls1.PopFront();
    cout << "After PopFront, ls1: ";
    ls1.PrintList();

    // Test Delete(int x)
    ls1.Delete(20);  // Deletes element with value 20
    cout << "After Delete(20), ls1: ";
    ls1.PrintList();
    
    // Test Delete(int x)
    ls1.Delete(22);  // Deletes element with value 20
    cout << "After Delete(22), ls1: ";
    ls1.PrintList();

    // Test Clear()
    ls1.Clear();
    cout << "After Clear, ls1 is empty: " << (ls1.isEmpty() ? "True" : "False") << endl;

    // Test PushBack on ls2 and append to ls1
    ls2.PushBack(100);
    ls2.PushBack(200);
    ls2.PushBack(300);
    ls2.PushBack(400);
    ls2.PushBack(500);
    ls2.PushBack(600);
    cout << "ls2 before Append: ";
    ls2.PrintList();

    ls1.Append(&ls2);
    cout << "After Append ls2 to ls1, ls1: ";
    ls1.PrintList();

    ls1.Clear();
    ls1.PushBack(33);
    // Test PopBack()
    ls1.PopBack();
    ls1.PopBack();
    ls1.PopBack();
    cout << "After PopBack, ls1: ";
    ls1.PrintList();

    ls1.Clear();
    ls1.PushFront(33);
    // Test PopFront()
    ls1.PopFront();
    ls1.PopFront();
    ls1.PopFront();
    cout << "After PopFront, ls1: ";
    ls1.PrintList();

    ls3.PushBack('a');
    ls3.PushBack('b');
    ls3.PushFront('c');
    cout << "After push ls3, ls3: ";
    ls3.PrintList();

    cout << ls3.PopBack() << endl;
}
