#include <cstdlib>
#include <iostream>
#include <ostream>
#include <stack>
#include <vector>
using namespace std;

//#define REDEFINE_RAND_MAX(n)

struct Queen{
    int x;
    int y;
    
    Queen(int xx=0, int yy=0) : x(xx), y(yy){};

    bool operator==(Queen const &q){
        return (x == q.x) || (y == q.y)
            || (x+y == q.x+q.y) || (x-y == q.x-q.y);
    }

    bool operator!=(Queen const &q){
        return ! (*this == q);
    }

    friend ostream& operator<<(ostream &out, const Queen &q){
        out << "(" << q.x << ", " << q.y << ")" << endl;
        return out;
    } 
};

void printQueen(stack<Queen> *ans){
    while(!ans->empty()){
        cout << ans->top() << endl;
        ans->pop();
    }
}

// iterate not correct
void placeQueenIt(int n){
    stack<Queen> *ans = new stack<Queen>;
    vector<bool> X (n, false);
    Queen q (0, 0);

    int i = q.x;
    do{
        while(i < X.size()){
            q.x = i;
            if(ans->empty() || (ans->top() != q && !X[i]) ){
                X[i] = true;
                ans->push(q);
                break;
            }

            i++;
        }

        if(ans->top().x == q.x && ans->top().y == q.y){
            (q.y)++;
            i = 0;
        } else{
            (q.y)--;
            i = ans->top().x;
            X[i] = false;
            i++;
            ans->pop();
        }
    } while(ans->empty() || ans->top().y < n-1);

    printQueen(ans);
}

int main(){
    placeQueenIt(8);
}
