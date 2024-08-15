#include <iostream>
using namespace std;

__int64_t fib(int n){
    return (2 > n)?
    (__int64_t)n
    : fib(n-1)+fib(n-2);
}

int main(void){
    int n = 50;
    for(int i = 0; i<=n; i++){
        cout << "fib(" << i << "): " << fib(i) << '\n';
    } 
}