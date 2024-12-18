#include <string>
#include "BST.h"
#include "Splay.h"
using namespace std;

int main(){
    BST<string> *dragonball = new Splay<string>();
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
    cout << dragonball->Root()->data << endl;
    cout << dragonball->Max(dragonball->Root())->data << endl;
    cout << dragonball->Min(dragonball->Root())->data << endl;
    cout << dragonball->Search(999)->data << endl;
    //cout << dragonball->Search(998)->data << endl;
    cout << dragonball->Search(79)->data << endl;
    cout << dragonball->Successor(666)->data << endl;
    cout << dragonball->Successor(513)->data << endl;
    cout << dragonball->Predecessor(513)->data << endl;
    cout << dragonball->Predecessor(79)->data << endl;
    cout << dragonball->Successor(79)->data << endl;
    cout << dragonball->Successor(69)->data << endl;
    dragonball->Delete(666);
    dragonball->Delete(667);
    dragonball->Delete(995);
    dragonball->Delete(79);
    dragonball->Inorder(dragonball->Root());
    cout << endl;
    dragonball->Levelorder();
    cout << endl;
    cout << dragonball->Rank(dragonball->Root(), 7)->data;
    cout << endl;
    dragonball->Delete(513);
    cout << dragonball->Root()->data << endl;
    dragonball->Inorder(dragonball->Root());
    cout << endl;
    dragonball->Levelorder();
    cout << endl;
    cout << dragonball->Rank(dragonball->Root(), 5)->data;
    cout << endl;

    BST<string> *dragonball2 = dragonball->Secede(dragonball->Search(888));
    dragonball2->Inorder(dragonball2->Root());
    cout << endl;
    dragonball2->Levelorder();
    cout << endl;
    dragonball->Inorder(dragonball->Root());
    cout << endl;
    dragonball->Levelorder();
    cout << endl;
    dragonball2->Insert(666, "西魯");
    dragonball2->Insert(995, "撒旦");
    dragonball2->Inorder(dragonball2->Root());
    cout << endl;
    dragonball2->Levelorder();
    cout << endl;
    dragonball2->Remove(dragonball2->Search(999));
    dragonball2->Inorder(dragonball2->Root());
    cout << endl;
    dragonball2->Levelorder();
    cout << endl;

    BST<string>* dragonball4 = new Splay<string>(66, "大魔王");
    dragonball4->Levelorder();
    cout << endl;

    delete dragonball;
    delete dragonball2;
    delete dragonball4;
}
