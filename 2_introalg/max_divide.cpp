#include <iostream>
using namespace std;

int maxR(int A[], int lo, int hi){ //[lo, hi)
    if(lo + 1 == hi) //len == 1, only 1 element
        return A[lo];
    else{
        int mi = (lo + hi) >> 1;
        return max(maxR(A, lo, mi), maxR(A, mi, hi));
    }
}

int main(void){
    int A[] = {72, 22, 88, 4, 13, 47};
    int len = sizeof(A)/sizeof(int);

    cout << maxR(A, 0, len) << endl;

    return 0;
}