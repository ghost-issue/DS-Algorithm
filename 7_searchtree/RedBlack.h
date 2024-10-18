#include <iostream>
#include "BST.h"
using namespace std;

template <typename T>
class RedBlack : public BST<T> {
    protected:
        void solveDoubleRed(Node<T> current);
        void solveDoubleBlack(Node<T> current);
    public:
        
};
