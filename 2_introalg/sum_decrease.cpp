#include <iostream>
using namespace std;

int sum(int A[], int n){
    if(n < 1)
        return 0;
    else
        return sum(A, n-1)+A[n-1]; // don't need n-- or --n
    //return 
    // (n < 1)?
    // 0: sum(A, n-1)+A[n-1]
}

int main(void){
    int A[] = {10, 5, 23, 89, 10285, 456, 56, 0};
    int n = sizeof(A)/sizeof(int);
    cout<<"sum of A: "<<sum(A, n)<<endl;
}