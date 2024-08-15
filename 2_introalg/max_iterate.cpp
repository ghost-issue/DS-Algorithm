#include <iostream>
using namespace std;
#define INT_MIN 0

int maxI(int A[], int n){
    int m = INT_MIN;
    for(int i = 0; i < n; i++) //O(n)
        m = max(m, A[i]);
    return m;
}

int main(void){
    int A[] = {72, 22, 88, 4, 13, 47};
    int len = sizeof(A)/sizeof(int);

    cout << maxI(A, len) << endl;

    return 0;
}