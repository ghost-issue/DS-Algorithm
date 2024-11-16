#include <iostream>
using namespace std;

// tail recursion
__int64_t fact(int n, __int64_t result=1){
    if(n > 0){
        return fact(n-1, n*result);
    } else{
        return result;
    }
}

// loop
__int64_t factL(int n){
    __int64_t result = n;
    while(n > 1){
        result *= --n;
    }
    return result;
}

int main(void){
    cout << fact(5, 1) << endl;
    cout << fact(30, 1) << endl;
    cout << factL(30) << endl;
    cout << factL(5) << endl;
}
