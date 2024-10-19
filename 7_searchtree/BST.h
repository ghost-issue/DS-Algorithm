// Binary Search BST
#ifndef BST_H
#define BST_H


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
    Node<T> *Connect34(Node<T> *a, Node<T> *b, Node<T> *c, // 3+4 Tree, for RedBlack and AVL
                        Node<T> *T0, Node<T> *T1, Node<T> *T2, Node<T> *T3);
    Node<T> *Rotate34(Node<T> *child);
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
     * TO      p(b)
     *      T1       c(c)   
     *            T2    T3
     * 
     * balanced:
     *         b
     *    a         c
     * T0   T1   T2   T3
     */
};


#endif
