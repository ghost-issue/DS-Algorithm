#include <iostream>
using namespace std;

void moveto(int no, char from, char to){
    cout << "將" << no << " 號盤子從" << from << "移動到" << to << endl;
}

void hanoi(int n, char a, char b, char c){
    if(n == 1){
        moveto(n, a, c);
    } else{
        hanoi(n - 1, a, c, b);
        moveto(n, a, c);
        hanoi(n-1, b, a, c);
    }
} // T(n) = 2 * T(n-1) + O(1)

int main(){
    // 3個盤子
    // up-> 1, 2, 3
    hanoi(3, 'A', 'B', 'C');
}
