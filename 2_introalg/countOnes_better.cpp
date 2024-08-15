#include <iostream>
#include <bitset>
#include <string>
using namespace std;

int countOnes(unsigned int n){
    int ones = 0;

    while(n > 0){
        ones++;
        n &= n - 1; //n = n&(n-1), O(k), k是1得數量
    }
    return ones;
}

int toBinary(unsigned int n){ //only positive
    string r; //O(1)

    while(n != 0){ //O(log(n))
        r += (n % 2 == 0) ? '0' : '1';
        n /= 2;
    }
    return stoi(r);
}

int main(void){
    unsigned int n;

    cin>>n;

    cout<<"toBinary: "<<toBinary(n)<<endl;

    bitset <32> bs(n);
    cout<<"bitset: "<<bs<<endl;

    cout<<"number of ones: "<<countOnes(n)<<endl;
}