#include <iostream>
using namespace std;

class Fib{
    private:
        __int64_t f, g;
    public:
        Fib(int n){
            f = 1;
            g = 0;
            while(g < n)
                next();
        }
        int get(){
            return g;
        }
        int next(){
            g += f;
            f = g -f;
            return g;
        }
        int prev(){
            f = g - f;
            g -= f;
            return g;
        }
};

int main(void){
    Fib inputNumber(3);
    
    cout << inputNumber.get() << '\n';

    for(int i = 0; i < 10; i++)
        cout << inputNumber.next() << ' ';
    cout << '\n';

    for(int i = 0; i < 10; i++)
        cout << inputNumber.prev() << ' ';
    cout << '\n';
}