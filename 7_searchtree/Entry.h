//#include <iostream>

template <typename K, typename V>
struct Entry {
    K key;
    V value;

    Entry(K k = K(), V v = V()) : key(k), value(v){}; // Give the default value to constructor
    Entry(const Entry<K, V> &e) : key(e.key), value(e.value){};

    bool operator<(const Entry<K, V> &e) { return key < e.key; }
    bool operator>(const Entry<K, V> &e) { return key > e.key; }
    bool operator==(const Entry<K, V> &e) { return key == e.key; }
    bool operator!=(const Entry<K, V> &e) { return key != e.key; }
};

//int main() {
//    Entry<int, std::string> e1;  // Uses default int and default string
//    std::cout << "e1.key = " << e1.key << ", e1.value = '" << e1.value << "'\n";
//
//    Entry<int, std::string> e2(42, "Hello");
//    std::cout << "e2.key = " << e2.key << ", e2.value = '" << e2.value << "'\n";
//
//    return 0;
//}
