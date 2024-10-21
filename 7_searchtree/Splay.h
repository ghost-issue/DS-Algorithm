#include "BST.h"
using namespace std;

template <typename T> 
class Splay : public BST<T> {
  private:
    Node<T> *splay(Node<T> *node);

  public:
    Node<T> *Search(const int &key) override;
    void Insert(const int &key, const T &data) override;
    bool Delete(const int &key) override;
};

template <typename T>
inline Node<T>* Splay<T>::Search(const int &key){
    Node<T> *current = this->root;

    while (this->isNode(current) && current->key != key) {
        if (current->key > key) {
            current = current->left;
        } else {
            current = current->right;
        }
    }

    return current;
}

template <typename T>
void Splay<T>::Insert(const int &key, const T &data){
    if (!this->isNode(Search(key))) {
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


    } else {
        Node<T> *exist = Search(key);
        exist->data = data;
        cout << key << " is already in tree!!" << endl;
    }
}

template <typename T>
bool Splay<T>::Delete(const int &key){
    Node<T> *current = nullptr;
    current = Search(key);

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

        delete current;

        return true;
    } else{
        return false;
    }
}
