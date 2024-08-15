#include <iostream>
using namespace std;
void swap(int &a, int &b)
{
    int tmp;
    tmp = a;
    a = b;
    b = tmp;
}

void bubblesortA(int n[], int len)
{
    bool sorted = false;//判斷是否排序完成

    while (!sorted)//要跳離loop, 要沒有找到逆序, sorted恆為True，！sorted為false跳出
    {
        sorted = true;//預設為正序
        for (int i = 1; i < len; i++)
        {
            if (n[i - 1] > n[i]) // i=0 i-1=-1
            {
                swap(n[i - 1], n[i]);
                sorted = false;//找到逆序，排序未完成
            }
        }
        len--;//最後元素必然就位
    }
}

int main(void)
{
    int n[] = {10, 9, 45, 44, 77};
    int len = sizeof(n)/sizeof(n[0]);

    cout << "origin array:\n";
    for (int i = 0; i < len; i++)
    {
        cout << n[i] << ' ';
    }
    cout << "\n";

    bubblesortA(n, len);
    cout << "bubble sorting:\n";
    for (int i = 0; i < len; i++)
    {
        cout << n[i] << ' ';
    }
    cout << "\n";

    //system("pause"); FOR Windows
    return 0;
}