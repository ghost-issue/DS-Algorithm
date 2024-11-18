#include <iostream>
using namespace std;


// Tail Recursive + DP
__int64_t fib(int n, __int64_t first=1, __int64_t second=1){
    if(n <= 1) return first;
    else return fib(n-1, second, first + second);
}

int main(){
    cout << fib(30) << endl;
    cout << fib(10) << endl;
}
