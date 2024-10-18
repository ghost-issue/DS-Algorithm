#include <iostream>
using namespace std;

// tail recursive? Not realy(+)
int sum(int A[], int lo, int hi){
    int min;
    if(lo == hi)
        return A[lo];
    else{
        min = (lo + hi) >> 1;
        return sum(A, lo, min)+sum(A, min+1, hi);
    }
}

int main(void){
    int A[] = {10, 5, 23, 89, 10285, 456, 56, 0};
    int n = sizeof(A)/sizeof(int);
    cout<<"sum of A: "<<sum(A, 0, n - 1)<<endl;
}
