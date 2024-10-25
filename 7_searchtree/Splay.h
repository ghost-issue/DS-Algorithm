#ifndef Splay_H
#define Splay_H

#include "BST.h"
using namespace std;

template <typename T> 
class Splay : public BST<T> {
  protected:
    Node<T> *splay(Node<T> *node);
    Node<T> *SearchIn(const int &key); // If searching failed, get previous node(not nullptr)
    void attachAsLChild(Node<T> *p, Node<T> *child){
        p->left = child;
        if(this->isNode(child)){
            child->parent = p;
        }
    }
    void attachAsRChild(Node<T> *p, Node<T> *child){
        p->right = child;
        if(this->isNode(child)){
            child->parent = p;
        }
    }

  public:
    // consturctor(Because of Secede() new Splay<T>())
    Splay() : BST<T>(){};
    Splay(Node<T> *a) : BST<T>(a){};
    Splay(int key, T data) : BST<T>(key, data){};

    Node<T> *SSearch(const int &key); //Splay Search, it can't override Search(), because it will affect Successor() and Predecessor()...
    BST<T> *Secede(Node<T> *current) override; // Remove subtree and return a subtree
    void Insert(const int &key, const T &data) override;
    bool Delete(const int &key) override;
};

template <typename T>
inline Node<T>* Splay<T>::splay(Node<T> *node){
    Node<T> *p = nullptr;
    Node<T> *g = nullptr;
    while(this->isNode(node)){
        p = node->parent;

        if(this->isNode(p)){
            g = p->parent;

            // 雙層splay
            if(this->isNode(g)){
                Node<T> *gg = g->parent;

                if(this->isRChild(node)){ // rotate(g) left, rotate(p) left
                    if(this->isRChild(p)){ 
                        attachAsRChild(p, node->left);
                        attachAsRChild(g, p->left);
                        attachAsLChild(node, p);
                        attachAsLChild(p, g);
                    } else{ // rotate(p) left, rotate(g) right
                        attachAsRChild(p, node->left);
                        attachAsLChild(g, node->right);
                        attachAsRChild(node, g);
                        attachAsLChild(node, p);
                    }
                } else{
                    if(this->isRChild(p)){ // rotate(p) right, rotate(g) left
                        attachAsRChild(g, node->left);
                        attachAsLChild(p, node->right);
                        attachAsRChild(node, p);
                        attachAsLChild(node, g);
                    } else{ // rotate(g) right, rotate(p) right
                        attachAsLChild(p, node->right);
                        attachAsLChild(g, p->right);
                        attachAsRChild(node, p);
                        attachAsRChild(p, g);
                    }
                }

                node->parent = gg;
                if(this->isNode(gg)){
                    if(gg->left == g){
                        gg->left = node;
                    } else{
                        gg->right = node;
                    }
                }

                this->updateSize(p);
                this->updateHeight(p);
                this->updateSize(g);
                this->updateHeight(g);
                this->updateSize(node);
                this->updateHeight(node);

                if(this->isRoot(node)){
                    break;
                }
            } else{ // 單層splay
                if(this->isLChild(node)){
                    attachAsLChild(p, node->right);
                    attachAsRChild(node, p);
                } else{
                    attachAsRChild(p, node->left);
                    attachAsLChild(node, p);
                }
                node->parent = nullptr;

                this->updateSize(p);
                this->updateHeight(p);
                break;
            }
        } else{
            break;
        }
    }

    return node;
}

template <typename T>
inline Node<T>* Splay<T>::SearchIn(const int &key){
    Node<T> *current = this->root;

    while (this->hasChild(current) && current->key != key) {
        if (current->key > key) {
            if(!this->isNode(current->left)){
                break;
            } else{
                current = current->left;
            }
        } else {
            if(!this->isNode(current->right)){
                break;
            } else{
                current = current->right;
            }
        }
    }

    return current;
}

template <typename T>
inline Node<T>* Splay<T>::SSearch(const int &key){
    Node<T> *r = SearchIn(key);
    this->root = splay(r);
    return this->root;
}

template <typename T>
inline BST<T>* Splay<T>::Secede(Node<T> *current){
    BST<T> *subtree = new Splay<T>(current);

    if(this->isNode(current)){
        this->FromParentTo(current, nullptr);
        this->updateSize(current->parent);
        this->updateHeight(current->parent);
        current->parent = nullptr;

    } else{
        cout << "Node is NULL!!" << endl;
    }

    return subtree;
}

template <typename T>
void Splay<T>::Insert(const int &key, const T &data){
    Node<T> *current = SSearch(key);

    if (this->isNode(current) && current->key == key){
        current->data = data;
        cout << key << " is already in tree!!" << endl;
    } else {
        Node<T> *newNode = new Node<T>(key, data);

        if (this->isEmpty()) {
            this->root = newNode;
        }

        if (this->isNode(current)) {
            if (current->key > key) {
                current->parent = newNode;
                newNode->right = current;
                BST<T> *treeL = Secede(current->left);
                this->AttachAsLS(newNode, treeL);
                this->root = newNode;
            } else if (current->key < key) {
                current->parent = newNode;
                newNode->left = current;
                BST<T> *treeR = Secede(current->right);
                this->AttachAsRS(newNode, treeR);
                this->root = newNode;
            }
        }

        // height
        this->updateHeight(current);
        // size
        this->updateSize(current);

    }
}

template <typename T>
bool Splay<T>::Delete(const int &key){
    Node<T> *current = nullptr;
    current = SSearch(key);

    if (this->isNode(current) && current->key == key) {
        if(this->hasRChild(current)){
            Node<T> *rootSucc = this->Successor(this->root->key);
            rootSucc->left = current->left;
            if(this->hasLChild(rootSucc)){
                rootSucc->left->parent = rootSucc;
            }
            current->left = nullptr;
            current->right->parent = nullptr;
            this->root = splay(rootSucc);
        } else if(this->hasLChild(current)){
            Node<T> *rootPrev = this->Predecessor(this->root->key);
            rootPrev->right = current->right;
            if(this->hasRChild(rootPrev)){
                rootPrev->right->parent = rootPrev;
            }
            current->right = nullptr;
            current->left->parent = nullptr;
            this->root = splay(rootPrev);
        } else{
            this->root = nullptr;
        }

        delete current;

        return true;
    } else{
        return false;
    }
}

#endif
