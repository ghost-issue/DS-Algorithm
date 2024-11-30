#include <iostream>
#include <iterator>
#include <string>
#include <vector>
#include <type_traits>
using namespace std;

// Base case: Print scalar types (like int, float, etc.)
template <typename T>
typename enable_if<is_arithmetic<T>::value>::type
printVector(const T& value) {
    cout << value << " ";
}

// Recursive case: Handle vectors of vectors (2D, 3D, ...)
template <typename T>
typename enable_if<!is_arithmetic<T>::value>::type
printVector(const T& vec) {
    for (const auto& inner : vec) {
        printVector(inner); // Recursively print sub-vectors
    }
    cout << endl; // Add newline for 2D and higher dimensions
}

string LCSR(string &s1, string &s2, string result=""){
    if(s1.length() == 0 || s2.length() == 0)
        return result;
    else if(*s1.rbegin() == *s2.rbegin()){
        result.insert(result.begin(), *s1.rbegin());
        s1.pop_back();
        s2.pop_back();
        return LCSR(s1, s2, result);
    } else{
        string str1=s1, str2=s2;
        s1.pop_back();
        s2.pop_back();

        return max(LCSR(s1, str2, result), LCSR(str1, s2, result), 
                [](const string &a, const string &b){ return a.length() < b.length(); });
    }
}

void LCS_DP(string &s1, string &s2){
    int rows=s1.length() + 1, cols=s2.length() + 1; // init
    int row, col;
    vector< vector<int> > vec(rows, vector<int>(cols, 0)); // init 2d-array

    for(auto c1 = s1.begin(); c1 != s1.end(); c1++){
        for(auto c2 = s2.begin(); c2 != s2.end(); c2++){
            row = c1 - s1.begin();
            col = c2 - s2.begin();
            row++; // start from vec[1][]
            col++; // start from vec[][1]

            if(*c1 == *c2){
                vec[row][col] = vec[row-1][col-1] + 1;
            } else{
                vec[row][col] = max(vec[row-1][col], vec[row][col-1]);
            }
        }
    }

    printVector(vec);
}

int main(){
    string a = "educational";
    string b = "advantage";

    LCS_DP(a, b);
    cout << LCSR(a, b) << endl;
}
