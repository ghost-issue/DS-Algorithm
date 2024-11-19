// C++

#include <iostream>
#include <vector>
#include <string>
#include <type_traits>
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

template <typename Container>
void print(const Container &container){
    for (auto it = container.begin(); it != container.end(); ++it) {
        if constexpr (std::is_same_v<typename Container::value_type, std::pair<const typename Container::key_type, typename Container::mapped_type>>) {
            // Handling map-like container (pair type)
            std::cout << it->first << ": " << it->second << std::endl;
        } else {
            // Handling vector-like container (single element type)
            std::cout << *it << std::endl;
        }
    }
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

// Base case: Print scalar types (like int, float, etc.)
template <typename T>
typename enable_if<is_arithmetic<T>::value>::type
printVector(const T& value) {
    cout << value << " ";
}

// Recursive case: Handle vectors of vectors (2D, 3D, ...)
template <typename T>
typename enable_if<!is_arithmetic<T>::value>::type
printVector(const T& vec) {
    for (const auto& inner : vec) {
        printVector(inner); // Recursively print sub-vectors
    }
    cout << endl; // Add newline for 2D and higher dimensions
}
