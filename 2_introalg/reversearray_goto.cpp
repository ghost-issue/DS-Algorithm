#include <iostream>
using namespace std;

void swap(int & a, int & b){
    int temp;
    temp = a;
    a = b;
    b = temp;
}

void reverse(int* A, int lo, int hi){
next:
    if(lo < hi){
        swap(A[lo], A[hi]);
        lo++;
        hi--;
        goto next;
    }
    return;
}

int main(void){
    int A[] = {1, 2, 3, 4, 5, 6};
    int len = sizeof(A)/sizeof(int);

    for(int i = 0; i<len ;i++)
        cout << A[i] << ' ';
    cout << '\n';

    reverse(A, 0, len - 1);
    for(int i = 0; i<len ;i++)
        cout << A[i] << ' ';
    cout << '\n';

    return 0;
}