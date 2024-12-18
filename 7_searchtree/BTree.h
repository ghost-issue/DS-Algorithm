#ifndef BTree_H
#define BTree_H

#include <iostream>
#include <vector>
#include <queue>
#include "../lib/print.h"
using namespace std;


template <typename T>
struct BNode{
    BNode<T> *parent;
    vector<T> key;
    vector<BNode<T> *> child; // 數量是key + 1

    BNode() : parent(nullptr){};
    BNode(T e, BNode<T> *lchild=nullptr, BNode<T> *rchild=nullptr):
        parent(nullptr){
        key.insert(key.begin(), e);
        child.insert(child.begin(), rchild);
        child.insert(child.begin(), lchild);
        if(lchild != nullptr){ lchild->parent = this; }
        if(rchild != nullptr){ rchild->parent = this; }
    }
    ~BNode(){};
};

template <typename T>
class BTree{
    protected:
        BNode<T> *root;
        BNode<T> *prev; // search()最後訪問的非空節點, 同時也用在左右兄弟姐妹
        int size;
        int order; // m階B Tree，為child數量上限
        void solveOverflow(BNode<T> *);
        void solveUnderflow(BNode<T> *);

        // type predicate
        bool isBNode(BNode<T> *node){ return node != nullptr; }
        bool hasParent(BNode<T> *node){ return isBNode(node) ? isBNode(node->parent) : false; }
        bool hasSibling(BNode<T> *node){
            if(hasParent(node)){
                for(auto sibling : node->parent->child){
                    if(isBNode(sibling) && sibling != node){
                        return true;
                    }
                }

                return false;
            } else{
                return false;
            }
        }
        bool hasLSibling(BNode<T> *node){
            if(hasSibling(node)){
                for(int i = 1; i < node->parent->child.size(); ++i){
                    if(node->parent->child[i] == node){
                        prev = node->parent->child[i-1]; // prev = left sibling
                        return true;
                    }
                }

                return false;
            } else{
                return false;
            }
        }
        bool hasRSibling(BNode<T> *node){
            if(hasSibling(node)){
                for(int i = 0; i < node->parent->child.size() - 1; ++i){
                    if(node->parent->child[i] == node){
                        prev = node->parent->child[i+1]; // prev = right sibling
                        return true;
                    }
                }

                return false;
            } else{
                return false;
            }
        }
        int isNChild(BNode<T> *node){
            if(hasParent(node)){
                for(int i = 0; i < node->parent->child.size(); ++i){
                    if(node->parent->child[i] == node){
                        return i;
                    }
                }

                cout << "it is werid!!" << endl;
                return -1;
            } else{
                cout << "it is root!!" << endl;
                return -1;
            }
        }
        int isNKey(BNode<T> *node,const T &key){
            if(isBNode(node)){
                for(int i = 0; i < node->key.size(); ++i){
                    if(node->key[i] == key){
                        return i;
                    }
                }
            }

            return -1;
        }
    public:
        BTree(int order=3) : size(0), order(order){ // 初始化預設3階B Tree，又稱為2-3樹，代表child的數量
            root = new BNode<T>();
            root->child.push_back(nullptr); // 跟child比key多一，所以預設0key, 1 null child
            prev = nullptr;
        };
        ~BTree() {
            Clear();
        };


        virtual void Levelorder(); // level0->leveln, left->right

        const int Order() { return order; }
        const int Size() { return size; }
        BNode<T> *&Root() { return root; }
        bool isEmpty() { return size == 0; }
        BNode<T> *Min(BNode<T> *current);
        BNode<T> *Max(BNode<T> *current);
        BNode<T> *Search(const T &e);
        void Insert(const T &e);
        bool Delete(const T &e);
        void Clear();
};

template <typename T> 
inline void BTree<T>::Levelorder() {
    queue<BNode<T> *> q;
    q.push(root);

    while (!q.empty() && !isEmpty()) {
        BNode<T> *tmp = q.front();
        q.pop();

        print(tmp->key.begin(), tmp->key.end());

        for(auto child : tmp->child){
            if(isBNode(child)){
                q.push(child);
            }
        }
    }
}

template <typename T>
inline BNode<T>* BTree<T>::Min(BNode<T> *current){
    if(isBNode(current)){
        while(isBNode( *(current->child.begin())) ){
            current = *(current->child.begin());
        }
    }

    return current;
}

template <typename T>
inline BNode<T>* BTree<T>::Max(BNode<T> *current){
    if(isBNode(current)){
        while(isBNode( *(current->child.rbegin())) ){
            current = *(current->child.rbegin());
        }
    }

    return current;
}

template <typename T>
inline BNode<T> *BTree<T>::Search(const T &e){
    BNode<T> *current = root;
    prev = nullptr;

    while(isBNode(current)){
        auto child = current->child.begin(), key = current->key.begin();
        
        while(child != current->child.end() && key != current->key.end()){
            if(e == *key){
                return current;
            } else if(e > *key){
                ++child;
            } else{
                break;
            }
            ++key;
        }

        prev = current;
        if(current->child.size() > 0)
            current = *child;
        else
            break;
    }

    return current;
}

template <typename T>
inline void BTree<T>::Insert(const T &e){
    BNode<T> *v = Search(e);
    int i = isNKey(v, e);

    if(isBNode(v) && i != -1){
        cout << e << " is exist in Tree!!" << endl;
        return;
    } else{
        for(i = 0; i < prev->key.size(); i++){
            if(e < prev->key[i]){
                break;
            }
        }
        prev->key.insert(prev->key.begin() + i, e);
        prev->child.insert(prev->child.begin() + i, nullptr);
        solveOverflow(prev);
        ++size;
    }
}

template <typename T>
inline void BTree<T>::solveOverflow(BNode<T> *current){
    while(isBNode(current) && current->child.size() > order){
        int index = order/2;
        BNode<T> *p = current->parent;

        cout << "Overflow" << endl;
        if(isBNode(p)){
            BNode<T> *newLeft= new BNode<T>();
            newLeft->parent = p;
            int parent_index = isNChild(current);
            p->key.insert(p->key.begin() + parent_index, current->key[index]);
            p->child.insert(p->child.begin() + parent_index, newLeft);

            for(int j = 0; j < index; ++j){
                newLeft->key.push_back(current->key[j]);
            }
            current->key.erase(current->key.begin(), current->key.begin() + index + 1);

            for(int j = 0; j <= index; ++j){
                newLeft->child.push_back(current->child[j]);

                if(isBNode(current->child[j])){
                    current->child[j]->parent = newLeft;
                }
            }
            current->child.erase(current->child.begin(), current->child.begin() + index + 1);

            current = p;
        } else{ // 原root容量滿了，建立新root
            BNode<T> *newRight = new BNode<T>();
            BNode<T> *newRoot = new BNode<T>(current->key[index], current, newRight);
            current->parent = newRoot;
            newRight->parent = newRoot;

            for(int j = index+1; j < current->key.size(); ++j){
                newRight->key.push_back(current->key[j]);
            }
            current->key.erase(current->key.begin() + index, current->key.end());

            for(int j = index+1; j < current->child.size(); ++j){
                newRight->child.push_back(current->child[j]);

                if(isBNode(current->child[j])){
                    current->child[j]->parent = newRight;
                }
            }
            current->child.erase(current->child.begin() + index + 1, current->child.end());

            root = newRoot;
            break;
        }
    }
}

template <typename T>
inline bool BTree<T>::Delete(const T &e){
    BNode<T> *v = Search(e);
    int i = isNKey(v, e);

    if(isBNode(v) && i != -1){
        if(v->child[0] != nullptr){ // find Successor
            BNode<T> *u = v->child[i+1];
            while(u->child[0] != nullptr){
                u = u->child[0];
            }
            v->key[i] = u->key[0];
            v = u;
            i = 0;
        }
        v->key.erase(v->key.begin() + i);
        v->child.erase(v->child.begin() + i);
        solveUnderflow(v);
        size--;
        return true;
    } else{
        cout << e << " is not in Tree!!" << endl;
        return false;
    }
}

template <typename T>
inline void BTree<T>::solveUnderflow(BNode<T> *current){
    int underbound = order/2;

    while(isBNode(current) && current->child.size() < underbound + 1){
        cout << "Underflow" << endl;

        if(hasLSibling(current)){
            BNode<T> *p = current->parent;
            int parent_index = isNChild(prev);
            int left_index = prev->key.size();
            --left_index;

            if(prev->child.size() > underbound + 1){ // prev is current's left sibling
                current->key.insert(current->key.begin(), p->key[parent_index]);
                current->child.insert(current->child.begin(), prev->child[left_index+1]);
                if(isBNode(prev->child[left_index+1])){ prev->child[left_index+1]->parent = current; }
                p->key.erase(p->key.begin() + parent_index);
                p->key.insert(p->key.begin() + parent_index, prev->key[left_index]);
                prev->key.pop_back();
                prev->child.pop_back();
                break;
            } else{
                current->key.insert(current->key.begin(), p->key[parent_index]);
                p->key.erase(p->key.begin() + parent_index);
                p->child.erase(p->child.begin() + parent_index);
                
                for(auto rbegin = prev->key.rbegin(); rbegin != prev->key.rend(); ++rbegin){
                    current->key.insert(current->key.begin(), *rbegin);
                }

                for(auto rbegin = prev->child.rbegin(); rbegin != prev->child.rend(); ++rbegin){
                    current->child.insert(current->child.begin(), *rbegin);

                    if(isBNode(*rbegin)){
                        (*rbegin)->parent = current;
                    }
                }

                current = p;
                delete prev; // avoids dangling, because of hasLSibling
            }
        } else if(hasRSibling(current)){
            BNode<T> *p = current->parent;
            int parent_index= isNChild(current);

            if(prev->child.size() > underbound + 1){ // prev is current's right sibling
                current->key.push_back(p->key[parent_index]);
                current->child.push_back(prev->child[0]);
                if(isBNode(prev->child[0])){ prev->child[0]->parent = current; }
                p->key.erase(p->key.begin() + parent_index);
                p->key.insert(p->key.begin() + parent_index, prev->key[0]);
                prev->key.erase(prev->key.begin());
                prev->child.erase(prev->child.begin());
                break;
            } else{
                current->key.push_back(p->key[parent_index]);
                p->key.erase(p->key.begin() + parent_index);
                p->child.erase(p->child.begin() + parent_index + 1);

                for(auto begin = prev->key.begin(); begin != prev->key.end(); ++begin){
                    current->key.push_back(*begin);
                }

                for(auto begin = prev->child.begin(); begin != prev->child.end(); ++begin){

                    current->child.push_back(*begin);
                    if(isBNode(*begin)){
                        (*begin)->parent = current;
                    }
                }

                current = p;
                delete prev; // avoids dangling, because of hasRSibling
            }
        } else{ // 沒有左右sibling就是root
            if(current->child.size() == 1 && current->child[0] != nullptr){
                root = current->child[0];
                root->parent = nullptr;
                delete current;
            }
            break;
        }
    }
}

template <typename T>
inline void BTree<T>::Clear(){
    if(isBNode(root)){
        queue<BNode<T> *> q;
        q.push(root);

        size = 0;
        order = 0;

        while(!q.empty()){
            BNode<T> *tmp = q.front();
            q.pop();

            for(auto child : tmp->child){
                if(child){
                    q.push(child);
                }
            }

            delete tmp;
        }

        root = nullptr;
        prev = nullptr;
    } else{
        cout << "Node is NULL!!" << endl;
    }
}
#endif
