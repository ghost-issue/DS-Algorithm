#include <iostream>
using namespace std;

void Hanoi(int n, Stack<Disk> &Sx, Stack<Disk> &Sy, Stack<Disk> &Sz){
    if(n > 0){
        Hanoi(n - 1, Sx, Sy, Sz);
        move(Sx, Sz);
        Hanoi(n - 1, Sx, Sy, Sz);
    }
}

int main(void){
    
}