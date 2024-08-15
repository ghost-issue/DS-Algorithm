#include <iostream>
using namespace std;

void swap(int &a, int &b) {
  int tmp;
  tmp = a;
  a = b;
  b = tmp;
}

void bubblesort(int n[], int l) {
  for (bool sorted = false; sorted = !sorted; l--) {
    for (int i = 1; i < l; i++) {
      if (n[i - 1] > n[i]) {
        swap(n[i - 1], n[i]);
        sorted = false;
      }
    }
  }
}


int main(void) {
  int n[] = {11, 9, 45, 44, 77};
  int l = sizeof(n) / sizeof(n[0]);

  cout << "origin array:\n";
  for (int i = 0; i < l; i++) {
    cout << n[i] << ' ';
  }
  cout << "\n";

  bubblesort(n, l);
  cout << "bubble sorting:\n";
  for (int i = 0; i < l; i++) {
    cout << n[i] << ' ';
  }
  cout << "\n";

  //system("pause");
  return 0;
}