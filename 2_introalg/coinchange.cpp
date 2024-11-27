// Gready Algorithm

#include <iostream>
#include <iterator>
#include <vector>
using namespace std;

const vector<int> coins = {1000, 500, 100, 50, 10, 5, 1};

vector<size_t>* coinChange(int money){
    vector<size_t> *num = new vector<size_t>(7, 0);
    size_t dis;

    for(auto it = coins.begin(); it != coins.end(); it++){
        while(money >= *it){
            money -= *it;
            dis = distance(coins.begin(), it);
            (*num)[dis]++;
        }
    }

    return num;
};


template <typename Iterator>
void print(const Iterator &iterator){
    size_t price = 0;
    size_t dis;
    for (auto it = iterator->begin(); it != iterator->end(); ++it) {
        if(*it > 0){
            dis = distance(iterator->begin(), it);
            std::cout << *it << " 個 " << coins[dis] << " 元 " << endl;
            price += (*it) * coins[dis];
        }
    }
    cout << "總共" << price << endl;
}

int main(){
    vector<size_t>* change = coinChange(8832);
    vector<size_t>* change1 = coinChange(382);
    vector<size_t>* change2 = coinChange(274);

    print(change);
    print(change1);
    print(change2);
}
