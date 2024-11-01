// B+ Tree
#include "BTree.h"
#include <map>
using namespace std;

template <typename K, typename V=void>
struct BpNode : public BNode<K>{ // only leaves are BpNode and internal nodes are BNode
    BpNode *next;
    map<K, V> data;

    BpNode() : BNode<K>(), next(nullptr){};
    BpNode(K key, V value, BNode<K> *lchild=nullptr, BNode<K> *rchild=nullptr): next(nullptr){
        this->parent = nullptr;
        data.insert({key, value});
        this->child.insert(this->child.begin(), rchild);
        this->child.insert(this->child.begin(), lchild);
        if(lchild != nullptr){ lchild->parent = this; }
        if(rchild != nullptr){ rchild->parent = this; }
    };
};

template <typename K, typename V=void>
class BpTree : public BTree<K>{
    protected:
        void solveOverflow(BNode<K> *) override;
        void solveUnderflow(BNode<K> *) override;
    public:
        BpTree(int order=3){
            this->size = 0;
            this->order = order;
            this->root = new BpNode<K, V>();
            this->root->child.push_back(nullptr);
            this->prev = nullptr;
        };

        
        BNode<K> *Predecessor(BNode<K> *current, const K &key);
        BNode<K> *Successor(BNode<K> *current, const K &key);
        BNode<K> *Search(const K &key) override;
        void Insert(const K &key, const V &value) override;
        bool Delete(const K &key, const V &value) override;
};

template <typename K, typename V>
inline BNode<K> *BpTree<K, V>::Predecessor(BNode<K> *current, const K &k){
    int i = this->isNKey(current, k);
    if(current->child[0] != nullptr){
        BNode<K> *prev = current->child[i];
        while( *(prev->child.rbegin()) != nullptr){
            prev = *(prev->child.rbegin());
        }
        current = prev;
    }

    return current;
}

template <typename K, typename V>
inline BNode<K> *BpTree<K, V>::Successor(BNode<K> *current, const K &k){
    int i = this->isNKey(current, k);
    if(current->child[0] != nullptr){
        BNode<K> *next = current->child[i+1];
        while(next->child[0] != nullptr){
            next = next->child[0];
        }
        current = next;
    }

    return current;
}

template <typename K, typename V>
inline BNode<K> *BpTree<K, V>::Search(const K &k){
    BNode<K> *current = this->root;
    this->prev = nullptr;

    while(isBNode(current)){
        auto child = current->child.begin(), key = current->key.begin();
        
        while(child != current->child.end() && key != current->key.end()){
            if(k == *key){
                return Successor(current, k); // put key's data to Succ leaf
            } else if(k > *key){
                ++child;
            } else{
                break;
            }
            ++key;
        }

        prev = current;
        current = *child;
    }

    return current;
}

template <typename K, typename V>
inline void BpTree<K, V>::Insert(const K &key, const V &value){
}

template <typename K, typename V>
inline void BpTree<K, V>::solveOverflow(BNode<K> *current){
}

template <typename K, typename V>
inline bool BpTree<K, V>::Delete(const K &key, const V &value){
}

template <typename K, typename V>
inline void BpTree<K, V>::solveUnderflow(BNode<K> *current){
}

