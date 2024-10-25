#include <iostream>
using namespace std;


template <typename T>
class Base{
    protected:
        T test;
    public:
        Base(T a) : test(a){};
        int getTest(){
            return test;
        }
        bool compare(Base<T> *a){
            return this->test < a->test;
        }
};

template <typename T>
class Derived : public Base<T>{
    public:
        Derived(T a) : Base<T>(a){};
};

int main(){
    Base<int> *tt1 = new Derived<int>(3);
    Base<int> *tt2 = new Derived<int>(4);
    cout << tt1->compare(tt2) << endl;
}
