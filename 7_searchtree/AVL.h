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

  public:
    void Insert(const int &key, const T &data) override;
    bool Delete(const int &key) override;
    Node<T> *RotateAt(Node<T> *current); // depends on (RotateLeft and RotateRight) or 2+3 Tree
    // Remove and Secede override with RotateAt
};

template <typename T>
inline void AVL<T>::Insert(const int &key, const T &data) {
    if (!BST<T>::isNode(BST<T>::Search(key))) {
        Node<T> *current = BST<T>::root;
        Node<T> *newNode = new Node<T>(key, data);

        if (!BST<T>::isNode(BST<T>::root)) {
            BST<T>::root = newNode;
        }

        // insert
        while (BST<T>::isNode(current)) {
            if (current->key > key && !BST<T>::isNode(current->left)) {
                newNode->parent = current;
                current->left = newNode;
                break;
            } else if (current->key < key && !BST<T>::isNode(current->right)) {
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
        while(BST<T>::isNode(current)) {
            if(!avlBalanced(current)){
                cout << "Rotate Nodes" << endl;
                current = BST<T>::Rotate34(current);
            } else{
                current = current->parent;
            }
        }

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
        if (!BST<T>::isNode(current->left) and
            !BST<T>::isNode(current->right)) { // 0 subtree
            if (BST<T>::isNode(current->parent)) {
                if (current->parent->left == current) {
                    current->parent->left = nullptr;
                } else {
                    current->parent->right = nullptr;
                }
            } else {
                current = nullptr;
                cout << "Empty Tree" << endl;
            }
        } else if (!BST<T>::isNode(current->left)) { // 1 right subtree
            if (BST<T>::isNode(current->parent)) {
                if (current->parent->left == current) {
                    current->parent->left = current->right;
                    current->right->parent = current->parent;
                } else {
                    current->parent->right = current->right;
                    current->right->parent = current->parent;
                }

            } else {
                BST<T>::root = current->right;
                BST<T>::root->parent = nullptr;
            }
        } else if (!BST<T>::isNode(current->right)) { // 1 left subtree
            if (BST<T>::isNode(current->parent)) {
                if (current->parent->left == current) {
                    current->parent->left = current->left;
                    current->left->parent = current->parent;
                } else {
                    current->parent->right = current->left;
                    current->left->parent = current->parent;
                }

            } else {
                BST<T>::root = current->left;
                BST<T>::root->parent = nullptr;
            }
        } else { // 2 subtrees
            Node<T> *previous = BST<T>::Predecessor(current->key);

            if (BST<T>::isNode(previous)) {
                Node<T> *tmp = previous;
                current->key = previous->key;
                current->data = previous->data;
                previous = current;
                current = tmp;

                if (BST<T>::isNode(current->parent)) {
                    if (current->parent->left == current) {
                        current->parent->left = current->left;
                    } else {
                        current->parent->right = current->left;
                    }

                    if (BST<T>::isNode(current->left)) {
                        current->left->parent = current->parent;
                    }
                }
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

        //check balanced by 3+4 Tree
        //while(BST<T>::isNode(current)) {
        //    if(!avlBalanced(current)){
        //        cout << "Rotate Nodes" << endl;
        //        current = BST<T>::Rotate34(current);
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
