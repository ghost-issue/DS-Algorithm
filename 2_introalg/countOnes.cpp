#include <iostream>
#include <bitset>
#include <string>
using namespace std;

int countOnes(unsigned int n){
    int ones = 0;

    while(n > 0){
        ones += (1 & n); //check the LSD is 1 or not, ex: 1 & 1001 = 1
        n >>= 1; //right shift(binary)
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