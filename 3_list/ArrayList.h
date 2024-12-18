#include <iostream>
using namespace std;

template <typename T>
class Vector;

template <typename T>
class ArrayList{
    friend class Vector<T>;
    private:
        T *array;
        int capacity;
        int length;
        void DoubleCapacity(int l=2);
    public:
        ArrayList<T>() : capacity(5), length(0){
            array = new T[capacity]();
        };
        ~ArrayList<T>(){
            delete [] array;
        }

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
void ArrayList<T>::DoubleCapacity(int l){
    cout << l << " times capacity!!" << endl;
    T *oldArray = array;
    capacity = l * capacity;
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
        DoubleCapacity();
    } 
    array[length] = x;
    length++;
}

template <typename T>
T ArrayList<T>::PopFront(){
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
            DoubleCapacity();
        }

        array[length] = l2->array[i];
        length++;
        i++;
    }
}
