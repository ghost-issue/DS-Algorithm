#include <iostream>
#include "BinaryTree.h"
#include "BST.h"
using namespace std;

int main(){
    // Node instantiation
    Node *nodeA = new Node('A'); Node *nodeB = new Node('B'); 
    Node *nodeC = new Node('C'); Node *nodeD = new Node('D'); 
    Node *nodeE = new Node('E'); Node *nodeF = new Node('F'); 
    Node *nodeG = new Node('G'); Node *nodeH = new Node('H'); 
    Node *nodeI = new Node('I');

    // construct the Binary Tree
    nodeA->left = nodeB; nodeA->right = nodeC; 
    nodeB->left = nodeD; nodeB->right = nodeE; 
    nodeE->left = nodeG; nodeE->right = nodeH; 
    nodeC->left = nodeF; nodeF->right = nodeI;

    Tree T(nodeA);

    T.Preorder(T.Root());
    std::cout << std::endl;
    T.Inorder(T.Root());
    std::cout << std::endl;
    T.Postorder(T.Root());
    std::cout << std::endl;
    T.Levelorder();
    std::cout << std::endl;    

    // Tree constructor
    Tree T1("ABCDEF000GH0I");

    T1.Preorder(T1.Root());
    std::cout << std::endl;
    T1.Inorder(T1.Root());
    std::cout << std::endl;
    T1.Postorder(T1.Root());
    std::cout << std::endl;
    T1.Levelorder();
    std::cout << std::endl;    

    T1.InsertLevelorder('K');
    cout << "Insert K" << endl;
    T1.Levelorder();
    std::cout << std::endl;    
    T1.InsertLevelorder('L');
    cout << "Insert L" << endl;
    T1.Levelorder();
    std::cout << std::endl;    
    T1.InsertLevelorder('M');
    cout << "Insert M" << endl;
    T1.Levelorder();
    std::cout << std::endl;    
    T1.InsertLevelorder('N');
    cout << "Insert N" << endl;
    T1.Levelorder();
    std::cout << std::endl;    

    return 0;
}
