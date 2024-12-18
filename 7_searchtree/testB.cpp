#include "BTree.h"
using namespace std;

int main(){
    BTree<int> *tree1 = new BTree<int>();

    tree1->Insert(36);
    tree1->Insert(77);
    tree1->Insert(53);
    tree1->Insert(89);
    tree1->Insert(19);
    tree1->Insert(41);
    tree1->Insert(51);
    tree1->Insert(75);
    tree1->Insert(79);
    tree1->Insert(84);
    tree1->Insert(97);
    tree1->Levelorder();

    tree1->Insert(23);
    tree1->Insert(29);
    tree1->Insert(45);
    tree1->Insert(90);
    tree1->Levelorder();
    cout << endl;
    cout << tree1->Max(tree1->Root())->key[0] << endl;
    cout << tree1->Max(tree1->Search(36))->key[0] << endl;
    cout << tree1->Min(tree1->Root())->key[0] << endl;
    cout << tree1->Min(tree1->Search(77))->key[0] << endl;
    cout << endl;

    BTree<int> *tree2 = new BTree<int>();
    tree2->Insert(36);
    tree2->Insert(77);
    tree2->Insert(53);
    tree2->Insert(89);
    tree2->Insert(19);
    tree2->Insert(41);
    tree2->Insert(51);
    tree2->Insert(75);
    tree2->Insert(64);
    tree2->Insert(79);
    tree2->Insert(84);
    tree2->Insert(97);
    tree2->Levelorder();

    tree2->Delete(41);
    tree2->Delete(53);
    tree2->Delete(75);
    tree2->Delete(84);
    tree2->Delete(51);
    tree2->Levelorder();

    tree2->Delete(87);
    tree2->Insert(64);

    cout << endl;
    cout << tree2->Max(tree2->Root())->key[0] << endl;
    cout << tree2->Max(tree2->Search(36))->key[0] << endl;
    cout << tree2->Min(tree2->Root())->key[0] << endl;
    cout << tree2->Min(tree2->Search(77))->key[0] << endl;
    cout << endl;

    delete tree1;
    delete tree2;
}
