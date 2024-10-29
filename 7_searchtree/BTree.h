#include <iostream>
#include <vector>
#include "Entry.h"
using namespace std;

template <typename T>
struct BTNode{
    BTNode<T> *parent;
    vector<T> key;
    vector<BTNode<T> *> child; // 數量是key + 1

    BTNode() : parent(nullptr){};
    BTNode(T e, BTNode<T> *left=nullptr, BTNode<T> *right=nullptr):
        parent(nullptr){
        key.insert(0, e);
        child.insert(0, left);
        child.insert(1, right);
        if(left != nullptr){ left->parent = this; }
        if(right != nullptr){ right->parent = this; }
    }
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
        BTree(int order=3) : size(0), order(order){ // 初始化預設3階B Tree，又稱為2-3樹，代表child的數量
            root = new BTree<T>();
            prev = nullptr;
        };

        bool isBTNode(BTNode<T> *node){ return node != nullptr; }
        bool hasParent(BTNode<T> *node){ return isBTNode(node) ? isBTNode(node->parent) : false; }
        bool hasSibling(BTNode<T> *node){
            if(hasParent(node)){
                for(auto sibling : node->parent->child){
                    if(isBTNode(sibling) && sibling != node){
                        return true;
                    }
                }

                return false;
            } else{
                return false;
            }
        }
        bool hasLSibling(BTNode<T> *node){
            if(hasSibling(node)){
                for(int i = 1; i < node->parent->child.size(); i++){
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
        bool hasRSibling(BTNode<T> *node){
            if(hasSibling(node)){
                for(int i = 0; i < node->parent->child.size() - 1; i++){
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
        int isNChild(BTNode<T> *node){
            if(hasParent(node)){
                for(int i = 0; i < node->parent->child.size(); i++){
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
        const int Order() { return order; }
        const int Size() { return size; }
        BTNode<T> *&Root() { return root; }
        bool isEmpty() { return size == 0; }
        BTNode<T> *Search(const T &e);
        void Insert(const T &e);
        bool Delete(const T &e);
};

template <typename T>
inline BTNode<T> *BTree<T>::Search(const T &e){
    BTNode<T> *current = root;
    prev = nullptr;

    while(isBTNode(current)){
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
        current = child;
    }

    return current;
}

template <typename T>
inline void BTree<T>::Insert(const T &e){
    BTNode<T> *v = Search(e);
    if(isBTNode(v)){
        cout << e << " is exist in Tree!!" << endl;
        return;
    } else{
        int i;
        for(i = 0; i < prev->key.size(); i++){
            if(e < prev->key[i]){
                break;
            }
        }
        prev->key.insert(i, e);
        prev->child.insert(i+1, nullptr);
        solveOverflow(prev);
        size++;
    }
}

template <typename T>
inline void BTree<T>::solveOverflow(BTNode<T> *current){
    while(isBTNode(current) && current->key.size() > order){
        int index = order/2;
        BTNode<T> *p = current->parent;

        if(isBTNode(p)){
            BTNode<T> *newLeft= new BTNode<T>();
            newLeft->parent = p;
            int left_index = isNChild(current);
            p->key.insert(p->key.begin() + left_index, current->key[index]);
            p->child.insert(p->child.begin() + left_index, newLeft);

            for(int j = 0; j < index; j++){
                newLeft->key.push_back(current->key[j]);
            }
            current->key.erase(current->key.begin(), current->key.begin() + index);

            for(int j = 0; j <= index; j++){
                newLeft->child.push_back(current->child[j]);
            }
            current->child.erase(current->child.begin(), current->child.begin() + index);

            current = p;
        } else{ // 原root容量滿了，建立新root
            BTNode<T> *newRight = new BTNode<T>();
            BTNode<T> *newRoot = new BTNode<T>(current->key[index], left=current, right=newRight);
            current->parent = newRoot;
            newRight->parent = newRoot;

            for(int j = index+1; j < current->key.size(); j++){
                newRight->key.push_back(current->key[j]);
            }
            current->key.erase(current->key.begin() + index, current->key.end());

            for(int j = index+1; j < current->child.size(); j++){
                newRight->child.push_back(current->child[j]);
            }
            current->child.erase(current->child.begin() + index + 1, current->child.end());

            root = newRoot;
            break;
        }
    }
}

template <typename T>
inline bool BTree<T>::Delete(const T &e){
    BTNode<T> *v = Search(e);

    if(isBTNode(v)){
        int i;
        for(i = 0; i < v->key.size(); i++){
            if(v->key[i] == e)
                break;
        }

        if(v->child[0] != nullptr){ // find Successor
            BTNode<T> *u = v->child[i+1];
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
    } else{
        cout << e << "is not in Tree!!" << endl;
        return false;
    }
}

template <typename T>
inline void BTree<T>::solveUnderflow(BTNode<T> *current){
    int underbound = order/2;

    while(current->key.size() < underbound && current != root){
        if(hasLSibling(current)){
            int parent_index = isNChild(prev);
            int left_index = prev->key.size();
            --left_index;
            if(prev->child.size() >= underbound + 1){
                current->key.insert(0, current->parent->key[parent_index]);
                current->child.insert(0, prev->child[left_index]);
                current->parent->key.erase(current->parent->key.begin() + parent_index);
                current->parent->key.insert(current->parent->key.begin() + parent_index, prev->key[left_index]);
                prev->key.pop_back();
                prev->child.pop_back();
                break;
            } else{
                current->key.insert(0, current->parent->key[parent_index]);
                current->parent->key.erase(current->parent->key.begin() + parent_index);
                current->parent->child.erase(current->parent->child.begin() + parent_index);
                
                for(auto rbegin = prev->key.rbegin(); rbegin != prev->key.rend(); ++rbegin){
                    current->key.insert(0, rbegin);
                }

                for(auto rbegin = prev->child.rbegin(); rbegin != prev->child.rend(); ++rbegin){
                    current->child.insert(0, rbegin);
                }

                delete prev;
            }
        } else if(hasRSibling(current)){
            int parent_key_index = isNChild(current);

            if(prev->child.size() >= underbound + 1){
                current->key.push_back(current->parent->key[parent_key_index]);
                current->child.push_back(prev->child[0]);
                current->parent->key.erase(current->parent->key.begin() + parent_key_index);
                current->parent->key.insert(current->parent->key.begin() + parent_key_index, prev->key[0]);
                prev->key.erase(0);
                prev->child.erase(0);
                break;
            } else{
                current->key.push_back(current->parent->key[parent_key_index]);
                current->parent->key.erase(current->parent->key.begin() + parent_key_index);
                current->parent->child.erase(current->parent->child.begin() + parent_key_index + 1);

                for(auto rbegin = prev->key.rbegin(); rbegin != prev->key.rend(); ++rbegin){
                    current->key.push_back(rbegin);
                }

                for(auto rbegin = prev->child.rbegin(); rbegin != prev->child.rend(); ++rbegin){
                    current->child.push_back(rbegin);
                }

                delete prev;
            }
        }
    }
}
