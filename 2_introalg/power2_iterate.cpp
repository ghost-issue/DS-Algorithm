#include <iostream>
using namespace std;

__int64_t power2 (int n){
    __int64_t pow = 1;
    __int64_t p = 2;
    while(n > 0){
        if(n & 1)
            pow *= p;
        n >>= 1;
        p *= p;
    }

    return pow;
}

int main(void){
    int n;

    cin>>n;
    cout<<power2(n)<<endl;
}