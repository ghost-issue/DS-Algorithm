#include "BinaryTree.h"
#include <ios>
#include <sstream>
using namespace std;

/* Construct a tree with (VLR LVR LRV)
 *
 * Construct tree by 2 of traversal(only 1 is impossible)
 * 
 */

int Tree::nthChar(stringstream &ss, char special){ // remove nth and return i
    stringstream result;
    int i=0;
    int n=-1;
    char ch;

    while(ss >> noskipws >> ch){
        if(ch != special){
            result << ch;
            ++i;
        } else{
            n = i;
        }
    }
    ss.str("");
    ss.clear();
    ss << result.str();

    return n;
}

int Tree::findChar(const string &str, char ch){ // return index
    size_t index = str.find(ch);
    if(index != string::npos){ // finding failed will return npos
        return static_cast<int>(index);
    } else{
        return -1;
    }
}

void Tree::VLR_LVR_Construct(string &preorder, string &inorder, Node *current){
    if(preorder.length() > 0 && inorder.length() > 0){
        stringstream vlr(preorder), lvr(inorder);
        string left1, left2, right1, right2;
        string vlr_str;
        int index;

        current->left = new Node();
        current->right = new Node();
        current->left->parent = current;
        current->right->parent = current;
        
        vlr >> current->data;
        vlr_str = vlr.str().substr(1);
        index = nthChar(lvr, current->data);

        left1 = vlr_str.substr(0, index);
        left2 = lvr.str().substr(0, index);
        right1 = vlr_str.substr(index);
        right2 = lvr.str().substr(index);
        VLR_LVR_Construct(left1, left2, current->left);
        VLR_LVR_Construct(right1, right2, current->right);
    }
}

void Tree::LVR_LRV_Construct(string &inorder, string &postorder, Node *current){
    if(inorder.length() > 0 && postorder.length() > 0){
        stringstream lvr(inorder);
        string left1, left2, right1, right2;
        int index;

        current->left = new Node();
        current->right = new Node();
        current->left->parent = current;
        current->right->parent = current;

        current->data = *postorder.rbegin();
        postorder.pop_back();
        index = nthChar(lvr, current->data);

        left1 = lvr.str().substr(0, index);
        left2 = postorder.substr(0, index);
        right1 = lvr.str().substr(index);
        right2 = postorder.substr(index);
        LVR_LRV_Construct(left1, left2, current->left);
        LVR_LRV_Construct(right1, right2, current->right);
    }
}

// known root and leftmost(lrv) and rightmost(vlr)
void Tree::VLR_LRV_Construct(string &preorder, string &postorder, Node *current){
    if(preorder.length() > 0 && postorder.length() > 0){
        stringstream vlr(preorder);
        string left1, left2, right1, right2;
        string vlr_str;
        char left_root;
        int index;

        current->left = new Node();
        current->right = new Node();
        current->left->parent = current;
        current->right->parent = current;

        vlr >> current->data;
        vlr_str = vlr.str().substr(1);
        postorder.pop_back();

        // when removing V, you would get left_root or right_root
        left_root = *vlr_str.begin();
        index = findChar(postorder, left_root);
        // or
        // right_root = *postorder.rbegin();
        // index = findChar(vlr_str, right_root);

        left1 = vlr_str.substr(0, index+1);
        left2 = postorder.substr(0, index+1);
        right1 = vlr_str.substr(index+1);
        right2 = postorder.substr(index+1);
        VLR_LRV_Construct(left1, left2, current->left);
        VLR_LRV_Construct(right1, right2, current->right);
    }
}

int main(void){
    string s1 = "KAMCBYPFH";
    string s2 = "MABCKYFPH";
    string s3 = "MBCAFHPYK";
    string a1 = "124895367";
    string a2 = "894526731";
    string s11 = "vlr_lvr";
    string s22 = "lvr_lrv";
    string s33 = "vlr_lrv";
    Tree t1(s1, s2, s11);
    t1.Levelorder();

    Tree t2(s2, s3, s22);
    t2.Levelorder();

    Tree t3(a1, a2, s33);
    t3.Levelorder();
}
