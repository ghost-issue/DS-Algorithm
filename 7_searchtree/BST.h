// Binary Search BST
#include <iostream>
#include <queue>
#include <sstream>
#include <string>
using namespace std;

template <typename T> 
class BST {
  private:
    // Node
    struct Node {
        Node *parent;
        Node *left;
        Node *right;
        int key;
        int size;
        T data;

        Node(int key, T data, int size=1)
            : parent(nullptr), left(nullptr), right(nullptr), key(key),
              size(size), data(data){};
    };
    bool isNode(Node *node){ return (node != nullptr) ? true : false;}

    Node *root;
  public:
    BST() : root(nullptr){};
    //BST(Node *a) : root(a){}; // Can't use because Node is private

    bool isEmpty() { return root == nullptr; };
    Node* Root() { return root; };
    void Preorder(Node *current);  // VLR
    void Inorder(Node *current);   // LVR, also sorting of BST
    void Postorder(Node *current); // LRV
    void Levelorder();             // level0->leveln, left->right

    // BST extension
    Node* Min(Node *current){
        if(isNode(current)){
            while(isNode(current->left)){
                current = current->left;
            }
        }

        return current;
    }
    Node* Max(Node *current){
        if(isNode(current)){
            while(isNode(current->right)){
                current = current->right;
            }
        }

        return current;
    }
    Node* Predecessor(int key){
        Node *current = Search(key);
        Node *previous = nullptr;

        if(isNode(current)){
            if(isNode(current->left)){
                previous = Max(current->left);
            } else if(isNode(current->parent)){
                previous = current->parent;
                while(isNode(previous) and current->key < previous->key){
                    previous = previous->parent;
                }
            } else{
                previous = nullptr;
            }
        }

        return previous;
    }
    Node* Successor(int key){
        Node *current = Search(key);
        Node *preceding = nullptr;

        if(isNode(current)){
            if(isNode(current->right)){
                preceding = Min(current->right);
            } else if(isNode(current->parent)){
                preceding = current->parent;
                while(isNode(preceding) and current->key > preceding->key){
                    preceding = preceding->parent;
                }
            } else{
                preceding = nullptr;
            }
        }

        return preceding;
    }
    Node* Search(int key){
        Node *current = root;

        while(isNode(current) && current->key != key){
            if (current->key > key){
                current = current->left;
            } else{
                current = current->right;
            }
        }

        return current;
    }
    void Insert(int key, T data){
        Node *current = root;
        Node *newNode = new Node(key , data);

        if(!isNode(root)){
            root = newNode;
        }

        while(isNode(current)){
            if(current->key == key){
                current->data = data;
                delete newNode;
                break;
            } else if (current->key > key){
                if(!isNode(current->left)){
                    newNode->parent = current;
                    current->left = newNode;
                    break;
                } else{
                    current = current->left;
                }
            } else{
                if(!isNode(current->right)){
                    newNode->parent = current;
                    current->right = newNode;
                    break;
                } else{
                    current = current->right;
                }
            }
        }

        // size
        while(isNode(current)){
            ++(current->size);
            current = current->parent;
        }
    }
    void Delete(int key){
        Node *current = nullptr;
        current = Search(key);

        if(isNode(current)){
            if(!isNode(current->left) and !isNode(current->right)){ // 0 subtree
                if(isNode(current->parent)){
                    if(current->parent->left == current){
                        current->parent->left = nullptr;
                    } else{
                        current->parent->right = nullptr;
                    }
                } else{
                    current = nullptr;
                    cout << "Empty Tree" << endl;
                }
            } else if(!isNode(current->left)){ // 1 subtree
                if(isNode(current->parent)){
                    if(current->parent->left == current){
                        current->parent->left = current->right;
                        current->right->parent = current->parent;
                    } else{
                        current->parent->right = current->right;
                        current->right->parent = current->parent;
                    }
                    
                } else{
                    root = current->right;
                    root->parent = nullptr;
                }
            } else if(!isNode(current->right)){ // 1 subtree
                if(isNode(current->parent)){
                    if(current->parent->left == current){
                        current->parent->left = current->left;
                        current->left->parent = current->parent;
                    } else{
                        current->parent->right = current->left;
                        current->left->parent = current->parent;
                    }
                    
                } else{
                    root = current->left;
                    root->parent = nullptr;
                }
            } else{ // 2 subtrees
                Node *previous = Predecessor(current->key);

                if(isNode(previous)){
                    Node *tmp = previous;
                    current->key = previous->key;
                    current->data = previous->data;
                    previous = current;
                    current = tmp;

                    if(isNode(current->parent)){
                        if(current->parent->left == current){
                            current->parent->left = current->left;
                        } else{
                            current->parent->right = current->left;
                        }

                        if(isNode(current->left)){
                            current->left->parent = current->parent;
                        }
                    }
                }
            }

            // size
            Node *tmp = current;
            while(isNode(current)){
                --(current->size);
                current = current->parent;
            }
            delete tmp;
        }
    }
};


template <typename T> 
inline void BST<T>::Preorder(Node *current) {
    if (isNode(current)) {
        cout << current->data << " " << current->size << ", ";
        Preorder(current->left);
        Preorder(current->right);
    }
};
template <typename T> 
inline void BST<T>::Inorder(Node *current) {
    if (isNode(current)) {
        Inorder(current->left);
        cout << current->data << " " << current->size << ", ";
        Inorder(current->right);
    }
};
template <typename T> 
inline void BST<T>::Postorder(Node *current) {
    if (isNode(current)) {
        Postorder(current->left);
        Postorder(current->right);
        cout << current->data << " " << current->size << ", ";
    }
};
template <typename T> 
inline void BST<T>::Levelorder() {
    queue<Node *> q;
    q.push(root);

    while (!q.empty()) {
        Node *tmp = q.front();
        q.pop();

        cout << tmp->data << " " << tmp->size << ", ";

        if (tmp->left != nullptr) {
            q.push(tmp->left);
        }

        if (tmp->right != nullptr) {
            q.push(tmp->right);
        }
    }
};
