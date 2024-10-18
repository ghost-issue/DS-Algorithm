// Binary Search BST
#include <iostream>
#include <queue>
using namespace std;

template <typename T> class AVL;

template <typename T> 
struct Node {
    Node *parent;
    Node *left;
    Node *right;
    int key;
    int size;
    int height;
    T data;

    Node(int key, T data, int size = 1, int height = 0)
        : parent(nullptr), left(nullptr), right(nullptr), key(key), size(size),
          height(height), data(data){};
};

template <typename T> 
class BST {
  private:
    Node<T> *root;
    bool isNode(Node<T> *node) { return (node != nullptr) ? true : false; }
    int Height(Node<T> *node) { return (isNode(node)) ? node->height : -1; }
    int Size(Node<T> *node) { return (isNode(node)) ? node->size : 0; }
    void updateHeight(Node<T> *current){
        while (isNode(current)) {
            current->height =
                1 + max(Height(current->left), Height(current->right));
            current = current->parent;
        }
    }
    void updateSize(Node<T> *current){
        while(isNode(current)) {
            current->size =
                1 + Size(current->left) + Size(current->right);
            current = current->parent;
        }
    }

  public:
    BST() : root(nullptr){};
    BST(Node<T> *a) : root(a){};

    bool isEmpty() { return root == nullptr; };
    Node<T> *Root() { return root; };
    void Preorder(Node<T> *current);  // VLR
    void Inorder(Node<T> *current);   // LVR, also sorting of BST
    void Postorder(Node<T> *current); // LRV
    void Levelorder();                // level0->leveln, left->right

    // BBST friend
    friend class AVL<T>;
    // friend class RedBlack<T>;
    // friend class BTree<T>; // B-Tree
    // friend class BpTree<T>; // B+Tree
    // friend class kdTree<T>;

    // BST extensions
    Node<T> *Min(Node<T> *current);
    Node<T> *Max(Node<T> *current);
    Node<T> *Predecessor(const int &key);
    Node<T> *Successor(const int &key);
    Node<T> *Search(const int &key);
    virtual void Insert(const int &key, const T &data);
    virtual bool Delete(const int &key);
    void AttachAsLS(Node<T> *current, BST<T> *&subtree);
    void AttachAsRS(Node<T> *current, BST<T> *&subtree);
    void Remove(Node<T> *current); // Remove subtree
    BST<T> *Secede(Node<T> *current); // Remove subtree and return a subtree
    Node<T> *Rank(Node<T> *current, int i = 0);

    // Balance feature
    virtual Node<T> *RotateAt(Node<T> *current); // Use Rotate Right and Rotate Left
    Node<T> *RotateRight(Node<T> *current);
    Node<T> *RotateLeft(Node<T> *current);
    Node<T> *Connect34(); // 3+4 Tree, for RedBlack and AVL
    /* Part of Tree: {T0, a, T1, b, T2, c, T3}
     * T: subtree
     * a, b, c: Node
     * 
     *         b
     *    a         c
     * T0   T1   T2   T3
     */
};

template <typename T> 
inline void BST<T>::Preorder(Node<T> *current) {
    if (isNode(current)) {
        cout << current->data << " " << current->size << ", ";
        Preorder(current->left);
        Preorder(current->right);
    }
}
template <typename T> 
inline void BST<T>::Inorder(Node<T> *current) {
    if (isNode(current)) {
        Inorder(current->left);
        cout << current->data << " " << current->size << ", ";
        Inorder(current->right);
    }
}
template <typename T> 
inline void BST<T>::Postorder(Node<T> *current) {
    if (isNode(current)) {
        Postorder(current->left);
        Postorder(current->right);
        cout << current->data << " " << current->size << ", ";
    }
}
template <typename T> 
inline void BST<T>::Levelorder() {
    queue<Node<T> *> q;
    q.push(root);

    while (!q.empty()) {
        Node<T> *tmp = q.front();
        q.pop();

        cout << tmp->data << " " << tmp->size << ", ";

        if (isNode(tmp->left)) {
            q.push(tmp->left);
        }

        if (isNode(tmp->right)) {
            q.push(tmp->right);
        }
    }
}

// BST extensions
template <typename T>
inline Node<T>* BST<T>::Min(Node<T> *current) {
    if (isNode(current)) {
        while (isNode(current->left)) {
            current = current->left;
        }
    }

    return current;
}
template <typename T>
inline Node<T>* BST<T>::Max(Node<T> *current) {
    if (isNode(current)) {
        while (isNode(current->right)) {
            current = current->right;
        }
    }

    return current;
}
template <typename T>
inline Node<T>* BST<T>::Predecessor(const int &key) {
    Node<T> *current = Search(key);
    Node<T> *previous = nullptr;

    if (isNode(current)) {
        if (isNode(current->left)) {
            previous = Max(current->left);
        } else if (isNode(current->parent)) {
            previous = current->parent;
            while (isNode(previous) and current->key < previous->key) {
                previous = previous->parent;
            }
        } else {
            previous = nullptr;
        }
    }

    return previous;
}
template <typename T>
inline Node<T>* BST<T>::Successor(const int &key) {
    Node<T> *current = Search(key);
    Node<T> *preceding = nullptr;

    if (isNode(current)) {
        if (isNode(current->right)) {
            preceding = Min(current->right);
        } else if (isNode(current->parent)) {
            preceding = current->parent;
            while (isNode(preceding) and current->key > preceding->key) {
                preceding = preceding->parent;
            }
        } else {
            preceding = nullptr;
        }
    }

    return preceding;
}
template <typename T>
inline Node<T>* BST<T>::Search(const int &key) {
    Node<T> *current = root;

    while (isNode(current) && current->key != key) {
        if (current->key > key) {
            current = current->left;
        } else {
            current = current->right;
        }
    }

    return current;
}
template <typename T>
inline void BST<T>::Insert(const int &key, const T &data) {
    Node<T> *current = root;
    Node<T> *newNode = new Node<T>(key, data);

    if (!isNode(root)) {
        root = newNode;
    }

    while (isNode(current)) {
        if (current->key == key) {
            current->data = data;
            delete newNode;
            break;
        } else if (current->key > key) {
            if (!isNode(current->left)) {
                newNode->parent = current;
                current->left = newNode;
                break;
            } else {
                current = current->left;
            }
        } else {
            if (!isNode(current->right)) {
                newNode->parent = current;
                current->right = newNode;
                break;
            } else {
                current = current->right;
            }
        }
    }

    //height
    updateHeight(current);

    // size
    updateSize(current);

    // old size update
    //while (isNode(current)) {
    //    ++(current->size);
    //    current = current->parent;
    //}

}
template <typename T>
inline bool BST<T>::Delete(const int &key) {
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

        // old size update
        //while (isNode(current)) {
        //    --(current->size);
        //    current = current->parent;
        //}

        delete current;

        return true;
    } else{
        return false;
    }
}
template <typename T>
inline void BST<T>::AttachAsLS(Node<T> *current, BST<T> *&subtree){
    if(isNode(current) && !isNode(current->left) && isNode(subtree->Root())){
        current->left = subtree->Root(); 
        current->left->parent = current;

        updateSize(current);
        updateHeight(current);
    } else{
        if(!isNode(current)){
            cout << "Node is not exist!!" << endl;
        } else if(isNode(current->left)){
            cout << "Node already has a left subtree!!" << endl;
        } else{
            cout << "Subtree is NULL!!" << endl;
        }
    }
}
template <typename T>
inline void BST<T>::AttachAsRS(Node<T> *current, BST<T> *&subtree){
    if(isNode(current) && !isNode(current->right) && isNode(subtree->Root())){
        current->right = subtree->Root(); 
        current->right->parent = current;

        updateSize(current);
        updateHeight(current);
    } else{
        if(!isNode(current)){
            cout << "Node is not exist!!" << endl;
        } else if(isNode(current->right)){
            cout << "Node already has a right subtree!!" << endl;
        } else{
            cout << "Subtree is NULL!!" << endl;
        }
    }
}
template <typename T>
inline void BST<T>::Remove(Node<T> *current){
    if(isNode(current)){
        queue<Node<T> *> q; 
        q.push(current);

        if (isNode(current->parent)) {
            if (current->parent->left == current) {
                current->parent->left = nullptr;
            } else {
                current->parent->right = nullptr;
            }
        } else {
            cout << "Empty Tree" << endl;
        }

        updateSize(current->parent);
        updateHeight(current->parent);

        while(!q.empty()){
            Node<T> *tmp = q.front();
            q.pop();

            if(isNode(tmp->left)){
                q.push(tmp->left);
            }

            if(isNode(tmp->right)){
                q.push(tmp->right);
            }

            delete tmp;
        }

    } else{
        cout << "Node is NULL!!" << endl;
    }
}
template <typename T>
inline BST<T>* BST<T>::Secede(Node<T> *current){
    if(isNode(current)){
        BST<T> *subtree = new BST<T>(current);

        if (isNode(current->parent)) {
            if (current->parent->left == current) {
                current->parent->left = nullptr;
            } else {
                current->parent->right = nullptr;
            }

            updateSize(current->parent);
            updateHeight(current->parent);
            current->parent = nullptr;
        } else {
            cout << "Secede All tree!!" << endl;
        }
        return subtree;
    } else{
        cout << "Node is NULL!!" << endl;
        return nullptr;
    }
}
template <typename T>
inline Node<T>* BST<T>::Rank(Node<T> *current, int i) {
    int left_size = 0;

    if (isNode(current)) {
        if (current->size < i) {
            return nullptr;
        } else if (isNode(current->left)) {
            left_size = current->left->size;
        }

        if (left_size + 1 == i) {
            return current;
        } else if (left_size + 1 > i) {
            return Rank(current->left, i);
        } else {
            return Rank(current->right, i - (left_size + 1));
        }
    } else {
        return nullptr;
    }
}

// Balance feature
template <typename T>
inline Node<T>* BST<T>::RotateRight(Node<T> *current){
    if(isNode(current) && isNode(current->left)){
        Node<T> *parentN = current->left;
        Node<T> *w = current->parent;
        //Node<T> *x = parentN->left;
        Node<T> *y = parentN->right;
        //Node<T> *z = current->right;

        // grand parent w
        parentN->parent = current->parent;
        if(isNode(w)){
            if(w->left == current){
                w->left = parentN;
            } else{
                w->right = parentN;
            }
        } else{
            root = parentN;
        }

        // child y
        current->left = parentN->right;
        if(isNode(y)){
            y->parent = current;
        }

        // current and parentN
        parentN->right = current;
        current->parent = parentN;

        updateSize(current);
        updateHeight(current);

        return parentN;
    } else{
        if(!isNode(current)){
            cout << "Node is NULL!!" << endl;
        } else{
            cout << "Node's left child is NULL!!" << endl;
        }
        return nullptr;
    }
}
template <typename T>
inline Node<T>* BST<T>::RotateLeft(Node<T> *current){
    if(isNode(current) && isNode(current->right)){
        Node<T> *parentN = current->right;
        Node<T> *w = current->parent;
        //Node<T> *x = current->left;
        Node<T> *y = parentN->left;
        //Node<T> *z = parentN->right;

        // grand parent w
        parentN->parent = current->parent;
        if(isNode(w)){
            if(w->left == current){
                w->left = parentN;
            } else{
                w->right = parentN;
            }
        } else{
            root = parentN;
        }

        // child y
        current->right = parentN->left;
        if(isNode(y)){
            y->parent = current;
        }

        // current and parentN
        parentN->left = current;
        current->parent = parentN;

        updateSize(current);
        updateHeight(current);

        return parentN;
    } else{
        if(!isNode(current)){
            cout << "Node is NULL!!" << endl;
        } else{
            cout << "Node's left child is NULL!!" << endl;
        }
        return nullptr;
    }
}
