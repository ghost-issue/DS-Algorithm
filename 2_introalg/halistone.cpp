#include <iostream>
using namespace std;

int halistone(int n){
    int length = 1;
    while(1 < n){
        n % 2? n = 3*n+1: n = n/2; 
        length++;
        }
    return length;
}

int main(void){
    int n;

    cin>>n;
    cout<<"lenght of halistone is "<<halistone(n)<<endl;
}