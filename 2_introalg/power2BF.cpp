#include <iostream>
using namespace std;

__int64_t power2BF(int n){
    __int64_t pow = 1;
    while(n-- > 0)
        pow <<= 1;
    return pow;
}

int main(void){
    int n;

    cin>>n;
    cout<<power2BF(n)<<endl;
}