// Binary Search BST
#ifndef BST_H
#define BST_H

#include <iostream>
#include <queue>
using namespace std;

template <typename T> class AVL;
template <typename T> class RedBlack;
template <typename T> class Splay;

enum{
    _black = false,
    _red = true,
};

template <typename T> 
struct Node {
    Node *parent;
    Node *left;
    Node *right;
    int key;
    int size;
    int height;
    T data;
    bool color;

    Node(int key, T data, int size = 1, int height = 0, bool color = _red)
        : parent(nullptr), left(nullptr), right(nullptr), key(key), size(size),
          height(height), data(data), color(color){};
    ~Node(){};
};

template <typename T> 
class BST {
  protected:
    Node<T> *root;
    Node<T> *p_c; // parent of current, only using in RBTree
    bool isNode(Node<T> *node) { return node != nullptr; }
    bool isRoot(Node<T> *node) { return isNode(node) ? (node->parent == nullptr) : false; }
    bool isLChild(Node<T> *node) { return hasParent(node) && (node->parent->left == node); } // this node is left child of its parent?
    bool isRChild(Node<T> *node) { return hasParent(node) && (node->parent->right == node); } // this node is right child of its parent?
    bool hasParent(Node<T> *node) { return isNode(node) ? (node->parent != nullptr) : false; }
    bool hasLChild(Node<T> *node) { return isNode(node) ? isNode(node->left) : false; }
    bool hasRChild(Node<T> *node) { return isNode(node) ? isNode(node->right) : false; }
    bool hasChild(Node<T> *node) { return hasLChild(node) || hasRChild(node); }
    bool hasBothChild(Node<T> *node) { return hasLChild(node) && hasRChild(node); }
    int Height(Node<T> *node) { return (isNode(node)) ? node->height : -1; }
    int Size(Node<T> *node) { return (isNode(node)) ? node->size : 0; }
    virtual void updateHeight(Node<T> *current){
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
    void FromParentTo(Node<T> *child, Node<T> *node){
        if(isNode(child)){
            if(isRoot(child)){
                root = node;
            } else{
                if(isLChild(child)){
                    child->parent->left = node;
                } else{
                    child->parent->right = node;
                }
            }
        } else{
            return;
        }
    }

  public:
    BST() : root(nullptr), p_c(nullptr){};
    BST(Node<T> *a) : root(a), p_c(nullptr){};
    BST(int key, T data) : p_c(nullptr){ root = new Node<T>(key, data); }
    virtual ~BST(){
        p_c = nullptr;
        Remove(root);
    }

    bool isEmpty() { return root == nullptr; };
    Node<T> *Root() { return root; };
    void Preorder(Node<T> *current);  // VLR
    void Inorder(Node<T> *current);   // LVR, also sorting of BST
    void Postorder(Node<T> *current); // LRV
    void Levelorder();                // level0->leveln, left->right

    // BBST friend and derive class(with template)
    //friend class AVL<T>;
    //friend class RedBlack<T>;
    //friend class Splay<T>;

    // BST extensions
    Node<T> *Min(Node<T> *current);
    Node<T> *Max(Node<T> *current);
    Node<T> *Predecessor(const int &key);
    Node<T> *Successor(const int &key);
    Node<T> *Search(const int &key);
    virtual void Insert(const int &key, const T &data);
    virtual bool Delete(const int &key);
    Node<T> *DeleteAt(Node<T> *&current); // succ of deleted node
    void AttachAsLS(Node<T> *current, BST<T> *&subtree);
    void AttachAsRS(Node<T> *current, BST<T> *&subtree);
    virtual void Remove(Node<T> *current); // Remove subtree
    virtual BST<T> *Secede(Node<T> *current); // Remove subtree and return a subtree
    Node<T> *Rank(Node<T> *current, int i = 0);

    // Balance feature
    Node<T> *RotateRight(Node<T> *current); // equal to 2+3 Tree
    Node<T> *RotateLeft(Node<T> *current);  // equal to 2+3 Tree
    Node<T> *Connect34(Node<T> *a, Node<T> *b, Node<T> *c, // 3+4 Tree, for RedBlack and AVL
                        Node<T> *T0, Node<T> *T1, Node<T> *T2, Node<T> *T3);
    Node<T> *Rotate34(Node<T> *c);
    /* Tree Sequence: {T0, a, T1, b, T2, c, T3}
     * T: subtree
     * g: grandparent, p: parent, c: child
     *
     *
     * g, p, c -> a, b, c
     * a, b, c: Node
     * 
     * (deleted and inserted x from child's node)
     * unbalanced:
     *    g(a)
     * T0      p(b)
     *      T1       c(c)   
     *            T2    T3
     * 
     * balanced:
     *         b
     *    a         c
     * T0   T1   T2   T3
     *
     *
     * return b;
     */

    Node<T> *Connect23(Node<T> *p, Node<T> *c,  // 2+3 Tree, equal to RotateRight and RotateLeft
                        Node<T> *T0, Node<T> *T1, Node<T> *T2);
    /* Tree Sequence: {T0, p, T1, c, T2}
     * T: subtree
     * p: parent, c: child
     *
     *
     * p, c: Node
     * 
     * (deleted and inserted x from child's node)
     * unbalanced:
     *    p
     * T0       c
     *      T1     T2
     * 
     * balanced(Rotate left):
     *         c
     *    p        T2
     * T0   T1
     *
     *
     * return c;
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

    while (!q.empty() && !isEmpty()) {
        Node<T> *tmp = q.front();
        q.pop();

        cout << tmp->data << " size:" << tmp->size << " color:" << tmp->color << ", ";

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

    if (hasLChild(current)) {
        previous = Max(current->left);
    } else if (hasParent(current)) {
        previous = current->parent;
        while (isNode(previous) and current->key < previous->key) {
            previous = previous->parent;
        }
    } else {
        previous = nullptr;
    }

    return previous;
}
template <typename T>
inline Node<T>* BST<T>::Successor(const int &key) {
    Node<T> *current = Search(key);
    Node<T> *preceding = nullptr;

    if (hasRChild(current)) {
        preceding = Min(current->right);
    } else if (hasParent(current)) {
        preceding = current->parent;
        while (isNode(preceding) and current->key > preceding->key) {
            preceding = preceding->parent;
        }
    } else {
        preceding = nullptr;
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

    if (isEmpty()) {
        root = newNode;
    }

    while (isNode(current)) {
        if (current->key == key) {
            current->data = data;
            delete newNode;
            break;
        } else if (current->key > key) {
            if (!hasLChild(current)) {
                newNode->parent = current;
                current->left = newNode;
                break;
            } else {
                current = current->left;
            }
        } else {
            if (!hasRChild(current)) {
                newNode->parent = current;
                current->right = newNode;
                break;
            } else {
                current = current->right;
            }
        }
    }

    // height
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
        if (!hasChild(current)) { // 0 subtree
            FromParentTo(current, nullptr);
        } else if (!hasLChild(current)) { // 1 right subtree
            FromParentTo(current, current->right);
            current->right->parent = current->parent;
        } else if (!hasRChild(current)) { // 1 left subtree
            FromParentTo(current, current->left);
            current->left->parent = current->parent;
        } else { // 2 subtrees
            Node<T> *previous = Predecessor(current->key);

            if (isNode(previous)) {
                Node<T> *tmp = previous;
                current->key = previous->key;
                current->data = previous->data;
                previous = current;
                current = tmp;

                FromParentTo(current, current->left);
                if (hasLChild(current))
                    current->left->parent = current->parent;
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
inline Node<T>* BST<T>::DeleteAt(Node<T> *&current){
    Node<T> * succ = nullptr;
    if (isNode(current)) {
        if (!hasChild(current)) { // 0 subtree
            FromParentTo(current, nullptr);
            succ = nullptr;
        } else if (!hasLChild(current)) { // 1 right subtree
            FromParentTo(current, current->right);
            current->right->parent = current->parent;
            succ = current->right;
        } else if (!hasRChild(current)) { // 1 left subtree
            FromParentTo(current, current->left);
            current->left->parent = current->parent;
            succ = current->left;
        } else { // 2 subtrees
            Node<T> *previous = Predecessor(current->key);

            if (isNode(previous)) {
                Node<T> *tmp = previous;
                current->key = previous->key;
                current->data = previous->data;
                previous = current;
                current = tmp;

                FromParentTo(current, current->left);
                if (hasLChild(current))
                    current->left->parent = current->parent;
                succ = current->left;
            }
        }

        // height
        updateHeight(current);
        // size
        updateSize(current);

        p_c = current->parent;
        delete current;
        current = nullptr; //fix dangling pointer

        return succ;
    } else{
        return nullptr;
    }
}
template <typename T>
inline void BST<T>::AttachAsLS(Node<T> *current, BST<T> *&subtree){
    if(isNode(current) && !hasLChild(current) && isRoot(subtree->root)){
        current->left = subtree->root; 
        current->left->parent = current;

        updateSize(current);
        updateHeight(current);
        
        delete subtree;
        subtree = nullptr;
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
    if(isNode(current) && !hasRChild(current) && isRoot(subtree->root)){
        current->right = subtree->root; 
        current->right->parent = current;

        updateSize(current);
        updateHeight(current);

        delete subtree;
        subtree = nullptr;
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

        FromParentTo(current, nullptr);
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
    BST<T> *subtree = new BST<T>(current);

    if(isNode(current)){
        FromParentTo(current, nullptr);
        updateSize(current->parent);
        updateHeight(current->parent);
        current->parent = nullptr;
    } else{
        cout << "Node is NULL!!" << endl;
    }

    return subtree;
}
template <typename T>
inline Node<T>* BST<T>::Rank(Node<T> *current, int i) {
    int left_size = 0;

    if (isNode(current)) {
        if (current->size < i) {
            return nullptr;
        } else if (hasLChild(current)) {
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
    if(isNode(current) && hasLChild(current)){
        Node<T> *parentN = current->left;
        Node<T> *w = current->parent;
        //Node<T> *x = parentN->left;
        Node<T> *y = parentN->right;
        //Node<T> *z = current->right;

        // grand parent w
        parentN->parent = w;
        FromParentTo(current, parentN);

        // child y
        current->left = y;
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
        parentN->parent = w;
        FromParentTo(current, parentN);

        // child y
        current->right = y;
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

// 3+4 Tree
template <typename T>
inline Node<T>* BST<T>::Connect34(Node<T> *a, Node<T> *b, Node<T> *c,
                        Node<T> *T0, Node<T> *T1, Node<T> *T2, Node<T> *T3){
    // T0, T3 keep same
    if(isNode(a)){
        a->right = T1;

        if(isNode(T1)){
            T1->parent = a;
        }

        updateSize(a);
        updateHeight(a);
    } 

    if(isNode(b)){
        b->left = a;
        b->right = c;

        if(isNode(a)){
            a->parent = b;
        }

        if(isNode(c)){
            c->parent = b;
        }

        updateSize(b);
        updateHeight(b);
    }

    if(isNode(c)){
        c->left = T2;

        if(isNode(T2)){ 
            T2->parent = c;
        }

        updateSize(c);
        updateHeight(c);
    }

    return b;
}
template <typename T>
inline Node<T>* BST<T>::Rotate34(Node<T> *child){
    Node<T> *p = child->parent;     
    if(isNode(p)){
        Node<T> *g = p->parent;

        if(!isNode(g)){
            return nullptr;
        }

        if(isLChild(child)){
            if(isLChild(p)){ // rotate(g) right
                FromParentTo(g, p);
                p->parent = g->parent;
                return Connect34(child, p, g, child->left, child->right, p->right, g->right);
            } else{ // rotate(p) right, rotate(g) left 
                FromParentTo(g, child);
                child->parent = g->parent;
                return Connect34(g, child, p, g->left, child->left, child->right, p->right);
            }
        } else{
            if(isLChild(p)){ // rotate(p) left, rotate(g) right
                FromParentTo(g, child);
                child->parent = g->parent;
                return Connect34(p, child, g, p->left, child->left, child->right, g->right);
            } else{ // rotate(g) left
                FromParentTo(g, p);
                p->parent = g->parent;
                return Connect34(g, p, child, g->left, p->left, child->left, child->right);
            }
        }

    } else{
        return nullptr;
    }
}

// 2+3 Tree
template <typename T>
inline Node<T>* BST<T>::Connect23(Node<T> *p, Node<T> *c,
                                Node<T> *T0, Node<T> *T1, Node<T> *T2){
    // T0, T2 keep same place
    // origin: p->parent <=> p <=> c <=> T1
    // Rotate: parent <=> c <=> p <=> T1
    if(isNode(c) && isNode(p)){
            FromParentTo(p, c); // parent->c
            // T1 may null
            if(c->key > p->key){ // c->p
                c->left = p;
            } else{
                c->right = p;
            }
            FromParentTo(c, T1); // p->T1

            c->parent = p->parent; 
            p->parent = c;
            if(isNode(T1)){
                T1->parent = p;
            }


            updateSize(p);
            updateHeight(p);
    }

    return c;
}

#endif
