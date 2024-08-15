#include <iostream>
using namespace std;

int shift(int * A ,int n, int s, int k){
    int b = A[s]; //frist element to last element
    int i = s;
    int j = (s+k) % n;
    int mov = 0;

    while(s != j){ //second to first, third to second .....
        A[i] = A[j];
        i = j;
        j = (j + k) % n;
        mov ++;
    }

    A[i] = b;
    return mov + 1;
}

void shift0(int * A, int n, int k){
    while(k--){
        shift(A, n, 0, 1); //mov k times
    }
}


int main(void) {
  int A[] = {1, 2, 3, 4, 5, 6, 7};
  int len = sizeof(A) / sizeof(int);

  for (int i = 0; i < len; i++)
    cout << A[i] << ' ';
  cout << '\n';

  shift0(A, len, 4);
  for (int i = 0; i < len; i++)
    cout << A[i] << ' ';
  cout << '\n';

  return 0;
}