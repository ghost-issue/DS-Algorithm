#include <iostream>
#include <vector>
using namespace std;

template <typename T>
struct BTNode{
    BTNode<T> *parent;
    vector<T> key;
    vector<BTNode<T> *> child;

    BTNode() : parent(nullptr){};
    BTNode(T e, BTNode<T> *left=nullptr, BTNode<T> *right=nullptr):
        parent(nullptr){
        key.insert(0, e);
        child.insert(0, left);
        child.insert(1, right);
        if(isBTNode(left)){ left->parent = this; }
        if(isBTNode(right)){ right->parent = this; }
    };
    bool isBTNode(BTNode *node){ return node != nullptr; }
};

template <typename T>
class BTree{
    protected:
        BTNode<T> *root;
        BTNode<T> *prev; // search()最後訪問的非空節點
        int size;
        int order; // B Tree layer
        void solveOverflow(BTNode<T> *);
        void solveUnderflow(BTNode<T> *);

    public:
        BTree(int order=3) : root(nullptr)
};
