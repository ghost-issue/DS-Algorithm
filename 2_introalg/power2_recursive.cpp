#include <iostream>
using namespace std;

inline __int64_t sqr(__int64_t a){
    return a*a;
}

__int64_t power2(int n){
    if(n == 0) return 1;
    return (n & 1) ? sqr(power2 (n >> 1)) << 1 : sqr(power2(n >> 1));
}

int main(void){
    int n;

    cin>>n;
    cout<<power2(n)<<endl;
}