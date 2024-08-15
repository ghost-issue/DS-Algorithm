#include <iostream>
using namespace std;

int sumI(int A[], int n){
    int sum; //O(1)

    for(int i = 0;i<n;i++){ //O(n)
        sum += A[i]; //O(1)
    }
    return sum;
}

int main(void){
    int A[] = {11, 2, 12364, 45, 78, 88};
    int n = sizeof(A)/sizeof(A[0]);

    cout<<"sumI(n): "<<sumI(A, n)<<endl;
}