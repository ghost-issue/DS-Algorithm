#include "BST.h"
#include <iostream>
#define Balanced(x) (Height(x->left) == Height(x->right))
#define BalFac(x) (Height(x->left) - Height(x->right))
#define avlBalanced(x) ((-2 < BalFac(x)) && (BalFac(x) < 2))
using namespace std;

template <typename T> 
class AVL : public BST<T> {
  public:
    void Insert(const int &key, const T &data) override {
        if (!isNode(Search(key))) {
            Node<T> *current = root;
            Node<T> *newNode = new Node<T>(key, data);

            if (!isNode(this->root)) {
                root = newNode;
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

        } else {
            cout << key << " is already in tree!!" << endl;
        }
    }

    bool Delete(const int &key) override {
        Node<T> *current = nullptr;
        current = Search(key);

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
                    root = current->right;
                    root->parent = nullptr;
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
                    root = current->left;
                    root->parent = nullptr;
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

            delete tmp;
        }
    }

    Node<T> *RotateAt(Node<T> *current) override {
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
};
