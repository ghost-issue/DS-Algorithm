#include "BST.h"
#ifndef AVL_H
#define AVL_H

#define Balanced(x) (Height(x->left) == Height(x->right))
#define BalFac(x) (Height(x->left) - Height(x->right))
#define avlBalanced(x) ((-2 < BalFac(x)) && (BalFac(x) < 2))
using namespace std;

template <typename T> 
class AVL : public BST<T> {
  public:
    void Insert(const int &key, const T &data) override;
    bool Delete(const int &key) override;
    Node<T> *RotateAt(Node<T> *current) override;
};

#endif
