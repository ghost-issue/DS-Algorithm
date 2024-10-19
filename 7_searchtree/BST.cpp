#include "BST.h"
using namespace std;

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

// 3+4 Tree
template <typename T>
inline Node<T>* BST<T>::Connect34(Node<T> *a, Node<T> *b, Node<T> *c,
                        Node<T> *T0, Node<T> *T1, Node<T> *T2, Node<T> *T3){
    // T0, T3 keep same place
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

        if(p->left == child){
            if(g->left == p){ // rotate(g) right
                return Connect34(child, p, g, child->left, child->right, p->right, g->right);
            } else{ // rotate(p) right, rotate(g) left 
                return Connect34(g, child, p, g->left, child->left, child->right, p->right);
            }
        } else{
            if(g->left == p){ // rotate(p) left, rotate(g) right
                return Connect34(p, child, g, p->left, child->left, child->right, g->right);
            } else{ // rotate(g) left
                return Connect34(g, p, child, g->left, p->left, child->left, child->right);
            }
        }

    } else{
        return nullptr;
    }
}
