#include <iostream>
using namespace std;

int maxR(int A[], int n){
    if(n < 2)
        return A[n-1]; //A[0]
    else
        return max(maxR(A, n-1), A[n-1]);
}

int main(void){
    int A[] = {72, 22, 88, 4, 13, 47};
    int len = sizeof(A)/sizeof(int);

    cout << maxR(A, len) << endl;

    return 0;
}