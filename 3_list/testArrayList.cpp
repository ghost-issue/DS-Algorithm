#include "ArrayList.h"
using namespace std;

int main(){
    ArrayList<int> ls1;
    ArrayList<int> ls2;
    ArrayList<char> ls3;

    // Test isEmpty() on an empty list
    cout << "ls1 is empty: " << (ls1.isEmpty() ? "True" : "False") << endl;

    // Test isFull() on a list (assuming the capacity is limited)
    cout << "ls1 is full: " << (ls1.isFull() ? "True" : "False") << endl;

    // Test PushBack()
    ls1.PushBack(10);
    ls1.PushBack(20);
    ls1.PushBack(30);
    ls1.PushBack(40);
    cout << "After PushBack, ls1: ";
    ls1.PrintList();  // Assuming PrintList() method to PrintList the list
    cout << "ls1 is full: " << (ls1.isFull() ? "True" : "False") << endl;

    // Test PushFront()
    ls1.PushFront(5);
    cout << "After PushFront, ls1: ";
    ls1.PrintList();
    cout << "ls1 is full: " << (ls1.isFull() ? "True" : "False") << endl;

    // Test PopBack()
    ls1.PopBack();
    cout << "After PopBack, ls1: ";
    ls1.PrintList();

    // Test PopFront()
    ls1.PopFront();
    cout << "After PopFront, ls1: ";
    ls1.PrintList();

    // Test Delete(int x)
    ls1.Delete(20);  // Deletes element with value 20
    cout << "After Delete(20), ls1: ";
    ls1.PrintList();
    
    // Test Delete(int x)
    ls1.Delete(22);  // Deletes element with value 20
    cout << "After Delete(22), ls1: ";
    ls1.PrintList();

    // Test Clear()
    ls1.Clear();
    cout << "After Clear, ls1 is empty: " << (ls1.isEmpty() ? "True" : "False") << endl;

    // Test PushBack on ls2 and append to ls1
    ls2.PushBack(100);
    ls2.PushBack(200);
    ls2.PushBack(300);
    ls2.PushBack(400);
    ls2.PushBack(500);
    ls2.PushBack(600);
    cout << "ls2 before Append: ";
    ls2.PrintList();

    ls1.Append(&ls2);
    cout << "After Append ls2 to ls1, ls1: ";
    ls1.PrintList();

    ls1.Clear();
    ls1.PushBack(33);
    // Test PopBack()
    ls1.PopBack();
    ls1.PopBack();
    ls1.PopBack();
    cout << "After PopBack, ls1: ";
    ls1.PrintList();

    ls1.Clear();
    ls1.PushFront(33);
    // Test PopFront()
    ls1.PopFront();
    ls1.PopFront();
    ls1.PopFront();
    cout << "After PopFront, ls1: ";
    ls1.PrintList();

    ls3.PushBack('a');
    ls3.PushBack('b');
    ls3.PushFront('c');
    cout << "After push ls3, ls3: ";
    ls3.PrintList();

    cout << ls3.PopBack() << endl;
}
