#ifndef RedBlack_H
#define RedBlack_H

#include "BST.h"
using namespace std;

// color _black: false
//       _red: true
//
// height: black height
// null(black height): -1
// null to first red (black height): -1
// null to first black (black height): 0
//
template <typename T>
class RedBlack : public BST<T> {
    protected:
        bool Color(Node<T> *node){ return this->isNode(node) ? node->color : _black; }
        bool isBlack(Node<T> *node){ return node == nullptr || !Color(node); }
        bool isRed(Node<T> *node){ return Color(node); }
        bool BlackHeightUpdated(Node<T> *node){
            return ( this->Height(node->left) == this->Height(node->right) ) &&
                ( this->Height(node) == (isRed(node) ? this->Height(node->left) : this->Height(node->left) + 1) );
        }
        void updateHeight(Node<T> *node) override{
            if(this->isNode(node)){
                node->height = max(this->Height(node->left), this->Height(node->right));
                if(isBlack(node)){ // Height(null) is -1
                    (node->height)++;
                }
            }
        }
        Node<T> *getSibling(Node<T> *current){
            Node<T> *p = nullptr;
            if(this->isNode(current)){
                p = current->parent;
            }

            if(this->isLChild(current)){
                return p->right;
            } else if(this->isRChild(current)){
                return p->left;
            } else{
                cout << "No sibling!" << endl;
                return nullptr;
            }
        }
        Node<T> *getAnotherChild(Node<T> *p, Node<T> *c1){ // only working in special case
            if(this->isNode(p)){
                if(p->left == c1){
                    return p->right;
                } else{
                    return p->left;
                }
            }
            return nullptr;
        }
        void solveDoubleRed(Node<T> *); // like B Tree solveOverflow
        void solveDoubleBlack(Node<T> *); // like B Tree solveUnderflow
    public:
        RedBlack() : BST<T>(){};
        RedBlack(Node<T> *a) : BST<T>(a){ this->root->color = _black; };
        RedBlack(int key, T data) : BST<T>(key, data){ this->root->color = _black; };
        ~RedBlack(){};

        void Insert(const int &key, const T &data) override;
        bool Delete(const int &key) override;
};

template <typename T>
inline void RedBlack<T>::solveDoubleRed(Node<T> *current){
    Node<T> *p = nullptr;
    if(this->isNode(current)){
        p = current->parent;
    }

    if(isRed(p)){
        cout << "double red nodes occur!!" << endl;
        Node<T> *u = getSibling(p);
        Node<T> *g = p->parent;

        // g 必然存在且為黑色(root必為黑色為前提)
        if(isBlack(u)){ // RR-1
            Node<T> *b = this->Rotate34(current);
            b->color = _black;
            g->color = _red;
            updateHeight(g);
            updateHeight(b);
        } else{ //RR-2
            p->color = _black;
            u->color = _black;
            updateHeight(p);
            updateHeight(u);
            if(!(g == this->root)){
                g->color = _red;
            }
            updateHeight(g);
            solveDoubleRed(g);
        }
    }
}

template <typename T>
inline void RedBlack<T>::solveDoubleBlack(Node<T> *current){

    Node<T> *s = getAnotherChild(this->p_c, current);

    if(!this->isNode(this->p_c)){
        updateHeight(current);
    } else{
        cout << "double black nodes occur!!" << endl;

        if(isBlack(s)){ // black s is impossible nullptr, why?
            if(isRed(s->left)){ // BB-1
                s->left->color = _black;
                s->color = this->p_c->color;
                this->p_c->color = _black;
                this->Rotate34(s->left);
            } else if(isRed(s->right)){ // BB-1
                s->right->color = _black;
                s->color = this->p_c->color;
                this->p_c->color = _black;
                this->Rotate34(s->right);
            } else if(isRed(this->p_c)){ // BB-2-R
                s->color = _red;
                this->p_c->color = _black;
                updateHeight(s);
            } else if(isBlack(this->p_c)){ // BB-2-B
                s->color = _red;
                updateHeight(s);
                Node<T>* cc = this->p_c;
                this->p_c = this->p_c->parent;
                solveDoubleBlack(cc);
            } else{
                cout << "get error?" << endl;
            }
        } else{ // red s, BB-3
            s->color = _black;
            this->p_c->color = _red;
            if(this->isLChild(s)){
                this->RotateRight(this->p_c);
            } else{
                this->RotateLeft(this->p_c);
            }
            solveDoubleBlack(current);
        }
    }

}

template <typename T>
inline void RedBlack<T>::Insert(const int &key, const T &data) {
    Node<T> *current = this->Search(key);
    if(this->isNode(current)){
        current->data = data;
        cout << key << " is already in tree!!" << endl;
    } else{
        current = this->root;
        Node<T> *newNode = new Node<T>(key, data);

        if (this->isEmpty()) {
            this->root = newNode;
            this->root->color = _black;
        }

        while(this->isNode(current)){
            if(current->key > key && !this->hasLChild(current)){
                newNode->parent = current;
                current->left = newNode;
                break;
            } else if(current->key < key && !this->hasRChild(current)){
                newNode->parent = current;
                current->right = newNode;
                break;
            }

            (current->key > key) ? current = current->left : current = current->right;
        }

        updateHeight(newNode);
        this->updateSize(current);
        solveDoubleRed(newNode);
    }
}

template <typename T>
inline bool RedBlack<T>::Delete(const int &key){
    Node<T> *current = this->Search(key);
    Node<T> *cc = nullptr;
    bool found_it = false;

    if(this->isNode(current)){ 
        found_it = true;
    }
    // 被optimizations搞到，init current->cc->foundit???
    //Node<T> *cc = this->DeleteAt(current);
    cc = this->DeleteAt(current); // after this line, you can't use current any more

    if(found_it){
        if(!this->isNode(this->p_c)){
            if(this->isRoot(cc)){
                cc->color = _black; // root
                updateHeight(cc);
            }
        } else if(BlackHeightUpdated(this->p_c)){
        } else if(isRed(cc)){
            cc->color = _black;
            updateHeight(cc);
        } else{
            solveDoubleBlack(cc);
        }

        this->updateSize(cc);
        return true;
    }else{
        cout << key << " isn't in Tree!" << endl;
        return false;
    }
}

#endif
