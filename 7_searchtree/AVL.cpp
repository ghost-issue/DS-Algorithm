#include "AVL.h"
using namespace std;

template <typename T>
void AVL<T>::Insert(const int &key, const T &data) {
    if (!isNode(this->Search(key))) {
        Node<T> *current = this->root;
        Node<T> *newNode = new Node<T>(key, data);

        if (!isNode(this->root)) {
            this->root = newNode;
        }

        // insert
        while (isNode(current)) {
            if (!isNode(current->left)) {
                newNode->parent = current;
                current->left = newNode;
                break;
            } else if (!isNode(current->right)) {
                newNode->parent = current;
                current->right = newNode;
                break;
            }

            // i++
            (current->key > key) ? current->left : current->right;
        }

        // height
        updateHeight(current);
        // size
        updateSize(current);

        // check balanced until root
        while (isNode(current)) {
            RotateAt(current);
        }

        // check balanced by 3+4 Tree
        //while(isNode(current)) {
        //    if(!avlBalanced(current)){
        //        cout << "Rotate Nodes" << endl;
        //        Rotate34(current);
        //    } else{
        //        current = current->parent;
        //    }
        //}

    } else {
        cout << key << " is already in tree!!" << endl;
    }
}

template <typename T>
bool AVL<T>::Delete(const int &key) {
    Node<T> *current = nullptr;
    current = this->Search(key);

    if (isNode(current)) {
        if (!isNode(current->left) and
            !isNode(current->right)) { // 0 subtree
            if (isNode(current->parent)) {
                if (current->parent->left == current) {
                    current->parent->left = nullptr;
                } else {
                    current->parent->right = nullptr;
                }
            } else {
                current = nullptr;
                cout << "Empty Tree" << endl;
            }
        } else if (!isNode(current->left)) { // 1 right subtree
            if (isNode(current->parent)) {
                if (current->parent->left == current) {
                    current->parent->left = current->right;
                    current->right->parent = current->parent;
                } else {
                    current->parent->right = current->right;
                    current->right->parent = current->parent;
                }

            } else {
                this->root = current->right;
                this->root->parent = nullptr;
            }
        } else if (!isNode(current->right)) { // 1 left subtree
            if (isNode(current->parent)) {
                if (current->parent->left == current) {
                    current->parent->left = current->left;
                    current->left->parent = current->parent;
                } else {
                    current->parent->right = current->left;
                    current->left->parent = current->parent;
                }

            } else {
                this->root = current->left;
                this->root->parent = nullptr;
            }
        } else { // 2 subtrees
            Node<T> *previous = Predecessor(current->key);

            if (isNode(previous)) {
                Node<T> *tmp = previous;
                current->key = previous->key;
                current->data = previous->data;
                previous = current;
                current = tmp;

                if (isNode(current->parent)) {
                    if (current->parent->left == current) {
                        current->parent->left = current->left;
                    } else {
                        current->parent->right = current->left;
                    }

                    if (isNode(current->left)) {
                        current->left->parent = current->parent;
                    }
                }
            }
        }

        // height
        updateHeight(current);
        // size
        updateSize(current);

        Node<T> *tmp = current;

        // check balanced until root
        while (isNode(current)) {
            RotateAt(current);
        }

        // check balanced by 3+4 Tree
        //while(isNode(current)) {
        //    if(!avlBalanced(current)){
        //        cout << "Rotate Nodes" << endl;
        //        Rotate34(current);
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
Node<T>* AVL<T>::RotateAt(Node<T> *current) {
    if (!avlBalanced(current)) {
        cout << "Rotate Nodes" << endl;

        if (BalFac(current) > 0) { // decrease left, rotateRight
            return RotateRight(current);
        } else { // decrease right, rotateLeft
            return RotateLeft(current);
        }
    } else {
        return current->parent;
    }
}
