#include <iostream>
using namespace std;

void swap(int &a, int &b) {
  int temp;
  temp = a;
  a = b;
  b = temp;
}

void reverse(int* A, int len){
    int hi = len - 1;
    int lo = 0;
    while(lo < hi)
        swap(A[lo++], A[hi--]);

    return;
}

void shift2(int* A, int n, int k){
    reverse(A, k);
    reverse(A+k, n-k);
    reverse(A, n);
} //O(3n)

int main(void) {
  int A[] = {1, 2, 3, 4, 5, 6, 7};
  int len = sizeof(A) / sizeof(int);

  for (int i = 0; i < len; i++)
    cout << A[i] << ' ';
  cout << '\n';

  shift2(A, len, 4);
  for (int i = 0; i < len; i++)
    cout << A[i] << ' ';
  cout << '\n';

  return 0;
}