#ifndef RedBlack_H
#define RedBlack_H

#include "BST.h"
using namespace std;

// color black: false
//       red: true
template <typename T>
class RedBlack : public BST<T> {
    protected:
        bool Color(Node<T> *node){ return this->isNode(node) ? node->color : false; }
        bool isBlack(Node<T> *node){ return node == nullptr || !Color(node); }
        bool isRed(Node<T> *node){ return Color(node); }
        int BlackHeightUpdated(Node<T> *node){
            return this->Height(node->left) == this->Height(node->right) &&
                (this->Height(node) == (isRed(node) ? this->Height(node->left) : this->Height(node->left) + 1));
        }
        int updateHeight(Node<T> *node);
        void solveDoubleRed(Node<T> *);
        void solveDoubleBlack(Node<T> *);
    public:
        void Insert(const int &key, const T &data) override;
        bool Delete(const int &key) override;
};

template <typename T>
inline void RedBlack<T>::solveDoubleRed(Node<T> *current){

}

template <typename T>
inline void RedBlack<T>::solveDoubleBlack(Node<T> *current){

}

template <typename T>
inline int RedBlack<T>::updateHeight(Node<T> *current){

}

template <typename T>
inline void RedBlack<T>::Insert(const int &key, const T &data) {

}

template <typename T>
inline bool RedBlack<T>::Delete(const int &key){

}

#endif
