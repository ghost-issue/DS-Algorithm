#include <iostream>
using namespace std;

void swap(int &a, int &b) {
    int temp;
    temp = a;
    a = b;
    b = temp;
}

// tail recursive: The final call is also recursive call(normal recursion is base case)
void reverse(int *A, int lo, int hi) {
    if (lo < hi) {
        swap(A[lo], A[hi]);
        reverse(A, lo + 1, hi - 1);
    }
}

int main(void) {
    int A[] = {1, 2, 3, 4, 5, 6, 7};
    int len = sizeof(A) / sizeof(int);

    for (int i = 0; i < len; i++)
        cout << A[i] << ' ';
    cout << '\n';

    reverse(A, 0, len - 1);
    for (int i = 0; i < len; i++)
        cout << A[i] << ' ';
    cout << '\n';

    return 0;
}
