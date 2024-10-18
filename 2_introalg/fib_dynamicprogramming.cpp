#include <iostream>
using namespace std;

// also call memoization
// prev is reference
__int64_t fib(int n, __int64_t &prev){
    if(n == 0){
        prev = 1; //fib[-1] = 1
        return 0; //fib[0] = 0
    }
    else{
        __int64_t prevPrev;
        prev = fib(n - 1, prevPrev);
        return prevPrev + prev;
    }
}

int main(void){
    int n = 50;
    for(int i = 0; i<=n; i++){
        __int64_t f;
        cout << "fib(" << i << "): " << fib(i, f) << '\n';
    } 
}
