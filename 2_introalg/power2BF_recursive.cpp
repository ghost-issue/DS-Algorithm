#include <iostream>
using namespace std;

__int64_t power2BF(int n){
    return (n < 1) ? 1 : power2BF(n - 1) << 1;
}

int main(void){
    int n;

    cin>>n;
    cout<<power2BF(n)<<endl;
}
