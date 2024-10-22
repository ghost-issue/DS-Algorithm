#include "BST.h"
using namespace std;

template <typename T> 
class Splay : public BST<T> {
  private:
    Node<T> *splay(Node<T> *node);

  public:
    Node<T> *SSearch(const int &key); //Splay Search
    void Insert(const int &key, const T &data) override;
    bool Delete(const int &key) override;
};

template <typename T>
inline Node<T>* Splay<T>::splay(Node<T> *node){
    if(isNode(node) && !this->isRoot(node)){
        Node<T> *attachR = this->Successor(this->Max(node));
        Node<T> *attachL = this->Predecessor(this->Min(node));
        BST<T> *newTree = this->Secede(node);

        // 雙層splay Successor
        while(isNode(attachR)){
            Node<T> *attachRR = this->Successor(this->Max(attachR)); // i++
            BST<T> originR = this->Secede(node->right);
            if(isNode(attachRR)){
                attachR = this->Successor(this->Max(attachRR)); // i++

                BST<T> *newR = this->Secede(attachRR);
                newR->AttachAsLS(newR->root->left, originR);
                newTree->AttachAsRS(newTree->root->right, newR);
            } else{ // 最後的單層
                BST<T> *newR = this->Secede(attachR);
                newR->AttachAsLS(newR->root->left, originR);
                newTree->AttachAsRS(newTree->root->right, newR);
                break;
            }
        }


        // 雙層splay Predecessor
        while(isNode(attachL)){
            Node<T> *attachLL = this->Predecessor(this->Min(attachL)); // i++
            BST<T> originL = this->Secede(node->left);
            if(isNode(attachLL)){
                attachL = this->Successor(this->Max(attachLL)); // i++

                BST<T> *newL = this->Secede(attachLL);
                newL->AttachAsRS(newL->root->right, originL);
                newTree->AttachAsLS(newTree->root->left, newL);
            } else{ // 最後的單層
                BST<T> *newL = this->Secede(attachL);
                newL->AttachAsRS(newL->root->right, originL);
                newTree->AttachAsLS(newTree->root->left, newL);
                break;
            }
        }

        this->updateHeight(newTree->root);
        this->updateSize(newTree->root);

        return newTree->root;
    } else{
        return this->root;
    }
}

template <typename T>
inline Node<T>* Splay<T>::SSearch(const int &key){
    Node<T> *r = this->Search(key);
    this->root = splay(r);
    return this->root;
}

template <typename T>
void Splay<T>::Insert(const int &key, const T &data){
    if (!this->isNode(SSearch(key))) {
        Node<T> *current = this->root;
        Node<T> *newNode = new Node<T>(key, data);

        if (this->isEmpty()) {
            this->root = newNode;
        }

        // insert rewrite
        while (this->isNode(current)) {
            if (current->key > key && !this->hasLChild(current)) {
                this->root = splay(current);
                current->parent = newNode;
                newNode->right = current;
                this->root = newNode;
                break;
            } else if (current->key < key && !this->hasRChild(current)) {
                this->root = splay(current);
                current->parent = newNode;
                newNode->left = current;
                this->root = newNode;
                break;
            }

            // i = i + 1
            (current->key > key) ? current = current->left : current = current->right;
        }

        // height
        this->updateHeight(current);
        // size
        this->updateSize(current);


    } else {
        Node<T> *exist = SSearch(key);
        exist->data = data;
        cout << key << " is already in tree!!" << endl;
    }
}

template <typename T>
bool Splay<T>::Delete(const int &key){
    Node<T> *current = nullptr;
    current = SSearch(key);

    if (this->isNode(current)) {
        this->root = splay(current);
        if(this->hasRChild(this->root)){
            Node<T> *rootSucc = this->Successor(this->root->key);
            rootSucc->left = current->left;
            rootSucc->left->parent = rootSucc;
            current->left = nullptr;
            current->right->parent = nullptr;
            this->root = splay(rootSucc);
        } else if(this->hasLChild(this->root)){
            Node<T> *rootPrev = this->Predecessor(this->root->key);
            rootPrev->right = current->right;
            rootPrev->right->parent = rootPrev;
            current->right = nullptr;
            current->right->parent = nullptr;
            this->root = splay(rootPrev);
        } else{
            this->root = nullptr;
        }

        // height
        this->updateHeight(current);
        // size
        this->updateSize(current);

        delete current;

        return true;
    } else{
        return false;
    }
}
