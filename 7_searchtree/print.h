#include <iostream>
#include <vector>
#include <string>
#include "Entry.h"
using namespace std;

// print
template <typename T>
void print(const T &begin, const T &end){
    for(auto elem = begin; elem != end; ++elem){
        cout << *elem << ' ';
    }
    cout << endl;
}

template <typename T>
void print(T a[], int size){
    T *ptr_a = a;

    print(ptr_a, ptr_a+size);
}

inline void print(string str){
    cout << str << endl;
}

template <typename K, typename V>
void print(const Entry<K, V> &begin, const Entry<K, V> &end){
    for(auto elem = begin; elem != end; ++elem){
        cout << (*elem).key << "-" << (*elem).data << ' ';
    }
    cout << endl;
}
