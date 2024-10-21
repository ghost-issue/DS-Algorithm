#ifndef AVL_H
#define AVL_H

#include "BST.h"
using namespace std;

template <typename T> 
class AVL : public BST<T> {
  private:
    bool Balanced(Node<T> *x){ return BST<T>::Height(x->left) == BST<T>::Height(x->right); }
    int BalFac(Node<T> *x){ return BST<T>::Height(x->left) - BST<T>::Height(x->right); }
    bool avlBalanced(Node<T> *x){ return (-2 < BalFac(x)) && (BalFac(x) < 2); }
    Node<T> *tallerChild(Node<T> *x){
        if(BalFac(x) > 0){
            return x->left;
        } else if(BalFac(x) < 0){
            return x->right;
        } else{
            if(BST<T>::isLChild(x)){
                return x->left;
            } else{
                return x->right;
            }
        }
    }

  public:
    void Insert(const int &key, const T &data) override;
    bool Delete(const int &key) override;
    Node<T> *RotateAt(Node<T> *current); // depends on (RotateLeft and RotateRight) or 2+3 Tree
    //void Remove(Node<T> *current);
    //AVL<T> *Secede(Node<T> *current);
};

template <typename T>
inline void AVL<T>::Insert(const int &key, const T &data) {
    if (!BST<T>::isNode(BST<T>::Search(key))) {
        Node<T> *current = BST<T>::root;
        Node<T> *newNode = new Node<T>(key, data);

        if (BST<T>::isEmpty()) {
            BST<T>::root = newNode;
        }

        // insert rewrite
        while (BST<T>::isNode(current)) {
            if (current->key > key && !BST<T>::hasLChild(current)) {
                newNode->parent = current;
                current->left = newNode;
                break;
            } else if (current->key < key && !BST<T>::hasRChild(current)) {
                newNode->parent = current;
                current->right = newNode;
                break;
            }

            // i = i + 1
            (current->key > key) ? current = current->left : current = current->right;
        }

        // height
        BST<T>::updateHeight(current);
        // size
        BST<T>::updateSize(current);

        // check balanced by RotateAt
        while (BST<T>::isNode(current)) {
            current = RotateAt(current);
            current = current->parent;
        }

        // check balanced by 3+4 Tree
        // get unbalanced node "current" and get "current's" grandson to Rotate34
        //while(BST<T>::isNode(current)) {
        //    if(!avlBalanced(current)){
        //        cout << "Rotate Nodes" << endl;
        //        current = BST<T>::Rotate34(tallerChild(tallerChild(current)));
        //    } else{
        //        current = current->parent;
        //    }
        //}

    } else {
        Node<T> *exist = BST<T>::Search(key);
        exist->data = data;
        cout << key << " is already in tree!!" << endl;
    }
}

template <typename T>
inline bool AVL<T>::Delete(const int &key) {
    Node<T> *current = nullptr;
    current = BST<T>::Search(key);

    if (BST<T>::isNode(current)) {
        if (!BST<T>::hasChild(current)) { // 0 subtree
            BST<T>::FromParentTo(current, nullptr);
        } else if (!BST<T>::hasLChild(current)) { // 1 right subtree
            BST<T>::FromParentTo(current, current->right);
            current->right->parent = current->parent;
        } else if (!BST<T>::hasRChild(current)) { // 1 left subtree
            BST<T>::FromParentTo(current, current->left);
            current->left->parent = current->parent;
        } else { // 2 subtrees
            Node<T> *previous = BST<T>::Predecessor(current->key);

            if (BST<T>::isNode(previous)) {
                Node<T> *tmp = previous;
                current->key = previous->key;
                current->data = previous->data;
                previous = current;
                current = tmp;

                BST<T>::FromParentTo(current, current->left);
                if (BST<T>::hasLChild(current))
                    current->left->parent = current->parent;
            }
        }

        // height
        BST<T>::updateHeight(current);
        // size
        BST<T>::updateSize(current);

        Node<T> *tmp = current;

        // check balanced by RotateAt
        while (BST<T>::isNode(current)) {
            current = RotateAt(current);
            current = current->parent;
        }

        // check balanced by 3+4 Tree
        // get unbalanced node "current" and get "current's" grandson to Rotate34
        //while(BST<T>::isNode(current)) {
        //    if(!avlBalanced(current)){
        //        cout << "Rotate Nodes" << endl;
        //        current = BST<T>::Rotate34(tallerChild(tallerChild(current)));
        //    } else{
        //        current = current->parent;
        //    }
        //}

        delete tmp;

        return true;
    } else{
        return false;
    }
}

template <typename T>
inline Node<T>* AVL<T>::RotateAt(Node<T> *current) {
    if (!avlBalanced(current)) {
        cout << "Rotate Nodes" << endl;

        if (BalFac(current) > 0) { // decrease left, rotateRight
            //return BST<T>::RotateRight(current);
            return BST<T>::Connect23(current, current->left, current->left->left, current->left->right, current->right);
        } else { // decrease right, rotateLeft
            //return BST<T>::RotateLeft(current);
            return BST<T>::Connect23(current, current->right, current->left, current->right->left, current->right->right);
        }
    } else{
        return current;
    } 
}

#endif
