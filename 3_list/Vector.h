#include "ArrayList.h"
#include <functional>
#include <cassert>  // for assert
#include <stdexcept>
using namespace std;


// wrapper class vs inheritant
template <typename T>
class Vector{
    protected:
        ArrayList<T> *vec;
        void swap(T &a, T &b);
        void bubbleSort(int lo, int len);
        void merge(int lo, int mid, int len);
        void mergeSort(int lo, int len);
    public:
        Vector(){
            vec = new ArrayList<T>();
        }
        ~Vector(){
            delete vec;
        }

        T vbegin(){ return &(vec->array[0]); } 
        T vend(){ return &(vec->array[vec->length]); } // as same as std::vector
        T& operator[](int index){
            if(index >= vec->length){
                throw out_of_range("Index out of range");
            }
            return vec->array[index];
        }
        T operator[](int index) const {
            if(index >= vec->length){
                throw out_of_range("Index out of range");
            }
            return vec->array[index];
        }

        bool empty(){ return vec->isEmpty(); }
        int size(){ return vec->length; }
        void reserve(int l){ vec->DoubleCapacity(l); }
        int capacity(){ return vec->capacity; }
        void clear(){ vec->Clear(); }
        void sort(int lo=0, int len=0, function<void(int, int)> sort_method=nullptr);
        int find(const T &x);
        int search(const T &x);
        void insert(const int &pos, T x);
        void Delete(const T &x){ vec->Delete(x); }
        void erase(const int &pos); // position
        void erase(int begin, int end); // [begin, end)
        void push_back(const T &x){ vec->PushBack(x); }
        void push_front(const T &x){ vec->PushFront(x); }
        T pop_back(){ return vec->PopBack(); }
        T pop_front(){ return vec->PopFront(); }
        void append(Vector &other){ vec->Append(other.vec); } // other still alive, after append
        void printvec(){ vec->PrintList(); }
};

template <typename T>
inline void Vector<T>::swap(T &a, T &b){
    T tmp;
    tmp = a;
    a = b;
    b = tmp;
}

template <typename T>
inline void Vector<T>::bubbleSort(int lo, int len) {
    bool sorted = false; // 判斷是否排序完成

    while (!sorted) // 要跳離loop, 要沒有找到逆序,
                    // sorted恆為True，！sorted為false跳出
    {
        sorted = true; // 預設為正序
        for (int i = lo; i < len; i++) {
            if (vec->array[i - 1] > vec->array[i]) // i=0 i-1=-1
            {
                swap(vec->array[i - 1], vec->array[i]);
                sorted = false; // 找到逆序，排序未完成
            }
        }
        len--; // 最後元素必然就位
    }
}

template <typename T>
inline void Vector<T>::merge(int lo, int mid, int len){
    bool flag = false; // modify right side(mid+1, hi)
    while(lo < mid){
        if(vec->array[lo] >= vec->array[mid]){
            swap(vec->array[lo], vec->array[mid]);
            flag = true;
        }
        lo++;
    }

    while(mid + 1 < len && flag){
        if(vec->array[mid] >= vec->array[mid+1]){
            swap(vec->array[mid], vec->array[mid+1]);
        }
        mid++;
    }
}

template <typename T>
inline void Vector<T>::mergeSort(int lo, int len){
    if(len - lo > 1){
        int mid = lo + (len - lo) / 2;
        mergeSort(lo, mid);
        mergeSort(mid, len);
        merge(lo, mid, len);
    }
}

template <typename T>
inline void Vector<T>::sort(int lo, int len, function<void(int, int)> sort_method){
    if(lo == 0 && len == 0){ // init
        len = vec->length;
    }

    if(sort_method){
        sort_method(lo, len);
    } else{ // default mergeSort()
        mergeSort(lo, len);
    }
}

template <typename T>
inline int Vector<T>::find(const T &x){
    for(int i = 0; i < vec->length; i++){
        if(vec->array[i] == x){
            return i;
        }
    }

    return -1;
}

template <typename T>
inline int Vector<T>::search(const T &x){ // prequisities sort
    int i = 0; 
    while(i < vec->length){
        if(vec->array[i] == x){
            break;
        } else if(vec->array[i] > x){
            break;
        }

        i++;
    }

    return i;
}

template <typename T>
inline void Vector<T>::insert(const int &pos, T x){
    if(pos <= vec->length){
        if(vec->isFull()){
            vec->DoubleCapacity();
        }

        int len = vec->length;
        while(len > pos){
            vec->array[len] = vec->array[len-1];
            len--;
        }
        vec->array[pos] = x;
        vec->length++;
    } else{
        cerr << "OutofRange: insert()" << endl;
    }
}

template <typename T>
inline void Vector<T>::erase(const int &pos){
    if(empty() || pos > vec->length - 1){
        cout << "Nothing can erase!" << endl;
    } else{
        int i = pos;
        while(i < vec->length){
            vec->array[i] = vec->array[i+1];
            i++;
        }
    }
    vec->length--;
}

template <typename T>
inline void Vector<T>::erase(int begin, int end){ // [begin, end)
    if(empty() || begin + 1 > end || end > vec->length){
        cout << "Nothing can erase!" << endl;
    } else{
        while(end < vec->length){
            vec->array[begin] = vec->array[end];
            begin++;
            end++;
        }
        vec->length -= (end-begin);
    }
}
