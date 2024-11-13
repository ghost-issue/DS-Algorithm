#include <iostream>
#include <queue>
#include <sstream>
#include <string>
using namespace std;

class Node {
  public:
    Node *parent;
    Node *left;
    Node *right;
    char data;

    Node() : parent(nullptr), left(nullptr), right(nullptr), data('0'){};
    Node(char s) : parent(nullptr), left(nullptr), right(nullptr), data(s){};

    friend class Tree;
};

class Tree {
  private:
    Node *root;
    int nthChar(stringstream &ss, char special); // remove special char from ss and return index
    int findChar(const string &str, char ch); // just return index

  public:
    Tree() : root(nullptr){};
    Tree(Node *a) : root(a){};
    Tree(const char *str) {
        stringstream ss;
        ss << str;

        root = new Node;
        ss >> root->data;

        LevelorderConstruct(ss);
    }
    Tree(string &str1, string &str2, const string &traversal){
        root = new Node();

        if(traversal == "vlr_lvr"){
            VLR_LVR_Construct(str1, str2, root);
        } else if(traversal == "lvr_lrv"){
            LVR_LRV_Construct(str1, str2, root);
        } else if(traversal == "vlr_lrv"){ // only working at full binary tree
            VLR_LRV_Construct(str1, str2, root);
        } else{
            cerr << "construct tree failed" << endl;
        }
    }

    void LevelorderConstruct(stringstream &ss);
    void InsertLevelorder(char data);

    bool isEmpty() { return root == nullptr; };
    Node* Root() { return root; };
    void Preorder(Node *current);  // VLR
    void Inorder(Node *current);   // LVR
    void Postorder(Node *current); // LRV
    void Levelorder();             // level0->leveln, left->right

    // VLR, LVR, LRV -> Tree
    void VLR_LVR_Construct(string &, string &, Node *);
    void LVR_LRV_Construct(string &, string &, Node *);
    void VLR_LRV_Construct(string &, string &, Node *);
};

inline void Tree::LevelorderConstruct(stringstream &ss) {
    queue<Node *> q;
    char data;
    q.push(root);

    while (!q.empty()) {
        Node *current = q.front();
        q.pop();

        // left
        if ((ss >> data) && (data != '0')) {
            Node *tmp = new Node(data);
            current->left = tmp;
            current->left->parent = current;
            q.push(current->left);
        }
        // right
        if ((ss >> data) && (data != '0')) {
            Node *tmp = new Node(data);
            current->right = tmp;
            current->right->parent = current;
            q.push(current->right);
        }
    }
};

inline void Tree::InsertLevelorder(char data) {
    queue<Node *> q;
    q.push(root);

    if(isEmpty()){
        q.pop();
        root = new Node(data);
    }

    while(!q.empty()){
        Node *current = q.front();
        q.pop();


        if (current->left != nullptr){
            q.push(current->left);
        } else{
            Node *newNode = new Node(data);
            newNode->parent = current;
            current->left = newNode;
            q.push(newNode);
            break;
        }
        if (current->right != nullptr){
            q.push(current->right);
        } else{
            Node *newNode = new Node(data);
            newNode->parent = current;
            current->right = newNode;
            q.push(newNode);
            break;
        }
    }
}

inline void Tree::Preorder(Node *current) {
    if (current != nullptr) {
        cout << current->data << " ";
        Preorder(current->left);
        Preorder(current->right);
    }
};
inline void Tree::Inorder(Node *current) {
    if (current != nullptr) {
        Inorder(current->left);
        cout << current->data << " ";
        Inorder(current->right);
    }
};
inline void Tree::Postorder(Node *current) {
    if (current != nullptr) {
        Postorder(current->left);
        Postorder(current->right);
        cout << current->data << " ";
    }
};
inline void Tree::Levelorder() {
    queue<Node *> q;
    q.push(root);

    while (!q.empty() && !isEmpty()) {
        Node *tmp = q.front();
        q.pop();

        cout << tmp->data << " ";

        if (tmp->left != nullptr) {
            q.push(tmp->left);
        }

        if (tmp->right != nullptr) {
            q.push(tmp->right);
        }
    }

    cout << endl;
};
