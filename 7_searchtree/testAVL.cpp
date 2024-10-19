#include <iostream>
#include <string>
#include "AVL.h"
using namespace std;

int main(){
    BST<string> *dragonball = new AVL<string>();
    dragonball->Insert(513, "比克");
    dragonball->Insert(8, "龜");
    dragonball->Insert(2, "克林");
    dragonball->Insert(79, "弗力札");
    dragonball->Insert(69, "基鈕");
    dragonball->Insert(888, "悟飯");
    dragonball->Insert(666, "西魯");
    dragonball->Insert(999, "普烏");
    dragonball->Insert(520, "16號");
    dragonball->Insert(881, "達爾");
    dragonball->Insert(995, "撒旦");
    dragonball->Insert(1991, "悟空");
    dragonball->Inorder(dragonball->Root());
    cout << endl;
    dragonball->Levelorder();
    cout << endl;
}
