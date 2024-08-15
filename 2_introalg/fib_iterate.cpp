#include <iostream>
using namespace std;

__int64_t fib(int n){
    __int64_t f = 1, g = 0;
    while(n-- > 0){
        g += f;
        f = g - f;
    }
    return g;
}

int main(void){
    int n = 50;
    for(int i = 0; i<=n; i++){
        cout << "fib(" << i << "): " << fib(i) << '\n';
    } 
}