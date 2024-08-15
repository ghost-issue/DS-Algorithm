#include <iostream>
using namespace std;

int shift(int * A ,int n, int s, int k){
    int b = A[s];
    int i = s;
    int j = (s+k) % n;
    int mov = 0;

    while(s != j){
        A[i] = A[j];
        i = j;
        j = (j + k) % n;
        mov ++;
    }

    A[i] = b;
    return mov + 1;
}


void shift1(int * A, int n, int k){
    for(int s = 0, mov = 0;mov < n;s++){ //O(g) = GCD(n, k), wrost case: n times(n >> k)
        mov += shift(A, n, s, k);
    }
}

int main(void) {
  int A[] = {1, 2, 3, 4, 5, 6, 7};
  int len = sizeof(A) / sizeof(int);

  for (int i = 0; i < len; i++)
    cout << A[i] << ' ';
  cout << '\n';

  shift1(A, len, 4);
  for (int i = 0; i < len; i++)
    cout << A[i] << ' ';
  cout << '\n';

  return 0;
}