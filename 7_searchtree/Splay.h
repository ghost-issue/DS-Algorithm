#include "BST.h"
using namespace std;

template <typename T> 
class Splay : public BST<T> {
  protected:
    Node<T> *splay(Node<T> *node);
    Node<T> *SearchIn(const int &key); // If searching failed, get previous node(not nullptr)

  public:
    // consturctor(Because of Secede() new Splay<T>())
    Splay() : BST<T>(){};
    Splay(Node<T> *a) : BST<T>(a){};

    Node<T> *SSearch(const int &key); //Splay Search, it can't override Search(), because it will affect Successor() and Predecessor()...
    BST<T> *Secede(Node<T> *current) override; // Remove subtree and return a subtree
    void Insert(const int &key, const T &data) override;
    bool Delete(const int &key) override;
};

template <typename T>
inline Node<T>* Splay<T>::splay(Node<T> *node){
    if(this->isNode(node) && !this->isRoot(node)){
        Node<T> *attachR = this->Successor(this->Max(node)->key);
        Node<T> *attachL = this->Predecessor(this->Min(node)->key);
        BST<T> *newTree = Secede(node);

        auto splay_succ_rotate = [&](){
            // 雙層splay Successor
            while(this->isNode(attachR)){
                Node<T> *attachRR = this->Successor(this->Max(attachR)->key); // i++
                BST<T> *originR = Secede(node->right);
                if(this->isNode(attachRR)){
                    attachR = this->Successor(this->Max(attachRR)->key); // i++

                    BST<T> *newR = Secede(attachRR);
                    newR->RotateRight(attachRR);
                    newR->AttachAsLS(newR->root, originR);
                    newTree->AttachAsRS(newTree->root, newR);
                } else{ // 最後的單層
                    BST<T> *newR = Secede(attachR);
                    newR->AttachAsLS(newR->root, originR);
                    newTree->AttachAsRS(newTree->root, newR);
                    break;
                }
            }
        };

        auto splay_prede_rotate = [&](){
            // 雙層splay Predecessor
            while(this->isNode(attachL)){
                Node<T> *attachLL = this->Predecessor(this->Min(attachL)->key); // i++
                BST<T> *originL = Secede(node->left);
                if(this->isNode(attachLL)){
                    attachL = this->Predecessor(this->Min(attachLL)->key); // i++

                    BST<T> *newL = Secede(attachLL);
                    newL->RotateLeft(attachLL);
                    newL->AttachAsRS(newL->root, originL);
                    newTree->AttachAsLS(newTree->root, newL);
                } else{ // 最後的單層
                    BST<T> *newL = Secede(attachL);
                    newL->AttachAsRS(newL->root, originL);
                    newTree->AttachAsLS(newTree->root, newL);
                    break;
                }
            }
        };


        // 假設succ和prede都存在就需要注意先後順序
        // 越接近newTree的要先做(size height較小者)
        if(this->isNode(attachL) && this->isNode(attachR)){
            if(attachL->size > attachR->size){
                splay_succ_rotate();
                splay_prede_rotate();
            } else{
                splay_prede_rotate();
                splay_succ_rotate();
            }
        } else{
            splay_succ_rotate();
            splay_prede_rotate();
        }


        this->updateHeight(newTree->root);
        this->updateSize(newTree->root);

        return newTree->root;
    } else{
        return this->root;
    }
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
