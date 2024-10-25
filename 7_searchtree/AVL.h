#ifndef AVL_H
#define AVL_H

#include "BST.h"
using namespace std;

template <typename T> 
class AVL : public BST<T> {
  protected:
    bool Balanced(Node<T> *x){ return this->Height(x->left) == this->Height(x->right); }
    int BalFac(Node<T> *x){ return this->Height(x->left) - this->Height(x->right); }
    bool avlBalanced(Node<T> *x){ return (-2 < BalFac(x)) && (BalFac(x) < 2); }
    Node<T> *tallerChild(Node<T> *x){
        if(BalFac(x) > 0){
            return x->left;
        } else if(BalFac(x) < 0){
            return x->right;
        } else{
            if(this->isLChild(x)){
                return x->left;
            } else{
                return x->right;
            }
        }
    }

  public:
    AVL() : BST<T>(){};
    AVL(Node<T> *a) : BST<T>(a){};
    AVL(int key, T data) : BST<T>(key, data){};

    void Insert(const int &key, const T &data) override;
    bool Delete(const int &key) override;
    Node<T> *RotateAt(Node<T> *current); // depends on (RotateLeft and RotateRight) or 2+3 Tree
    void Remove(Node<T> *current) override; // Remove subtree (only work with 3+4 Tree, why?)
    BST<T> *Secede(Node<T> *current) override; // Remove subtree and return a subtree (only work with 3+4 Tree, why?)
};

template <typename T>
inline void AVL<T>::Insert(const int &key, const T &data) {
    if (!this->isNode(this->Search(key))) {
        Node<T> *current = this->root;
        Node<T> *newNode = new Node<T>(key, data);

        if (this->isEmpty()) {
            this->root = newNode;
        }

        // insert rewrite
        while (this->isNode(current)) {
            if (current->key > key && !this->hasLChild(current)) {
                newNode->parent = current;
                current->left = newNode;
                break;
            } else if (current->key < key && !this->hasRChild(current)) {
                newNode->parent = current;
                current->right = newNode;
                break;
            }

            // i = i + 1
            (current->key > key) ? current = current->left : current = current->right;
        }

        // height
        this->updateHeight(current);
        // size
        this->updateSize(current);

        // check balanced by RotateAt
        while (this->isNode(current)) {
            current = RotateAt(current);
            current = current->parent;
        }

        // check balanced by 3+4 Tree
        // get unbalanced node "current" and get "current's" grandson to Rotate34
        //while(this->isNode(current)) {
        //    if(!avlBalanced(current)){
        //        cout << "Rotate Nodes" << endl;
        //        current = this->Rotate34(tallerChild(tallerChild(current)));
        //    } else{
        //        current = current->parent;
        //    }
        //}

    } else {
        Node<T> *exist = this->Search(key);
        exist->data = data;
        cout << key << " is already in tree!!" << endl;
    }
}

template <typename T>
inline bool AVL<T>::Delete(const int &key) {
    Node<T> *current = nullptr;
    current = this->Search(key);

    if (this->isNode(current)) {
        if (!this->hasChild(current)) { // 0 subtree
            this->FromParentTo(current, nullptr);
        } else if (!this->hasLChild(current)) { // 1 right subtree
            this->FromParentTo(current, current->right);
            current->right->parent = current->parent;
        } else if (!this->hasRChild(current)) { // 1 left subtree
            this->FromParentTo(current, current->left);
            current->left->parent = current->parent;
        } else { // 2 subtrees
            Node<T> *previous = this->Predecessor(current->key);

            if (this->isNode(previous)) {
                Node<T> *tmp = previous;
                current->key = previous->key;
                current->data = previous->data;
                previous = current;
                current = tmp;

                this->FromParentTo(current, current->left);
                if (this->hasLChild(current))
                    current->left->parent = current->parent;
            }
        }

        // height
        this->updateHeight(current);
        // size
        this->updateSize(current);

        Node<T> *tmp = current;

        // check balanced by RotateAt
        while (this->isNode(current)) {
            current = RotateAt(current);
            current = current->parent;
        }

        // check balanced by 3+4 Tree
        // get unbalanced node "current" and get "current's" grandson to Rotate34
        //while(this->isNode(current)) {
        //    if(!avlBalanced(current)){
        //        cout << "Rotate Nodes" << endl;
        //        current = this->Rotate34(tallerChild(tallerChild(current)));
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
            //return this->RotateRight(current);
            return this->Connect23(current, current->left, current->left->left, current->left->right, current->right);
        } else { // decrease right, rotateLeft
            //return this->RotateLeft(current);
            return this->Connect23(current, current->right, current->left, current->right->left, current->right->right);
        }
    } else{
        return current;
    } 
}

template <typename T>
inline void AVL<T>::Remove(Node<T> *current){
    if(this->isNode(current)){
        queue<Node<T> *> q; 
        q.push(current);

        this->FromParentTo(current, nullptr);
        this->updateSize(current->parent);
        this->updateHeight(current->parent);

        Node<T> *node = current->parent;
        // check balanced by 3+4 Tree
        // get unbalanced node "current" and get "current's" grandson to Rotate34
        while(this->isNode(node)) {
            if(!avlBalanced(node)){
                cout << "Rotate Nodes" << endl;
                node = this->Rotate34(tallerChild(tallerChild(node)));
            } else{
                node = node->parent;
            }
        }

        while(!q.empty()){
            Node<T> *tmp = q.front();
            q.pop();

            if(this->isNode(tmp->left)){
                q.push(tmp->left);
            }

            if(this->isNode(tmp->right)){
                q.push(tmp->right);
            }

            delete tmp;
        }

    } else{
        cout << "Node is NULL!!" << endl;
    }
}

template <typename T>
inline BST<T>* AVL<T>::Secede(Node<T> *current){
    BST<T> *subtree = new AVL<T>(current);

    if(this->isNode(current)){
        Node<T> *node = current->parent;

        this->FromParentTo(current, nullptr);
        this->updateSize(current->parent);
        this->updateHeight(current->parent);
        current->parent = nullptr;

        // check balanced by 3+4 Tree
        // get unbalanced node "current" and get "current's" grandson to Rotate34
        while(this->isNode(node)) {
            if(!avlBalanced(node)){
                cout << "Rotate Nodes" << endl;
                node = this->Rotate34(tallerChild(tallerChild(node)));
            } else{
                node = node->parent;
            }
        }

    } else{
        cout << "Node is NULL!!" << endl;
    }

    return subtree;
}

#endif
