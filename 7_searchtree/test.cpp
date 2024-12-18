#include <string>
#include "BST.h"
using namespace std;

int main(){
    BST<string> *dragonball = new BST<string>();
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
    dragonball2->Remove(dragonball2->Search(520));
    dragonball2->Inorder(dragonball2->Root());
    cout << endl;
    dragonball2->Levelorder();
    cout << endl;

    BST<string>* dragonball3 = new BST<string>();
    dragonball3->Insert(520, "16號");
    dragonball3->Insert(881, "達爾");
    dragonball3->Inorder(dragonball3->Root());
    cout << endl;
    dragonball2->AttachAsLS(dragonball2->Root(), dragonball3);
    dragonball2->Inorder(dragonball2->Root());
    cout << endl;
    dragonball2->Levelorder();
    cout << endl;
    dragonball->AttachAsRS(dragonball->Root(), dragonball2);
//    dragonball->Inorder(dragonball->Root());
//    cout << endl;
//    dragonball->Levelorder();
//    cout << endl;
//    dragonball3->Delete(666);
//    dragonball3->Delete(520); // core dumped
//    //dragonball3->Delete(881); // core dumped
//    dragonball->Inorder(dragonball->Root());
//    cout << endl;
//    dragonball->Levelorder();
//    cout << endl;
//    dragonball->Inorder(dragonball->RotateLeft(dragonball->Root()));
//    cout << endl;
//    dragonball->Levelorder();
//    cout << endl;
//    dragonball->RotateRight(dragonball->Search(69));
//    dragonball->Inorder(dragonball->Root());
//    cout << endl;
//    dragonball->Levelorder();
//    cout << endl;
//    dragonball2->Levelorder();
//    cout << endl;
//    dragonball3->Levelorder(); // core dumped root missing
//    cout << endl;

    BST<string>* dragonball4 = new BST<string>(66, "大魔王");
    dragonball4->Levelorder();
    cout << endl;
    /*attachLS attachRS cause core dumped*/
    delete dragonball;
    delete dragonball4;
}
