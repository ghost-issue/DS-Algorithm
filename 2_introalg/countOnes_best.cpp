#include <iostream>
#include <bitset>
#include <string>
#define POW(c) (1 << (c))
#define MASK(c) (((unsigned long) -1) / (POW(POW(c)) + 1))
using namespace std;

#define ROUND(n, c) (((n) & MASK(c)) + ((n) >> POW(c) & MASK(c)))

int countOnes2(unsigned int n){
    n = ROUND(n, 0);
    n = ROUND(n, 1);
    n = ROUND(n, 2);
    n = ROUND(n, 3);
    n = ROUND(n, 4);
    return n;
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

    cout<<"number of ones: "<<countOnes2(n)<<endl;
}
