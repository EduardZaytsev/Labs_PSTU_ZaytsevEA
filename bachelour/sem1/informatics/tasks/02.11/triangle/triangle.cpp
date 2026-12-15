#include <iostream>
using namespace std;

int main()
{
    int n;
    cin >> n;

    if (n % 2 == 0) {
        cout << "Ошибка" << endl;
        return 0;
    }

    for (int i = n / 2; i >= 0; i--) {
        for (int j = 0; j < i; j++)
            cout << " ";
        for (int j = 0; j < n-2*i; j++)
            cout << "*";
        cout << endl;
    }

    return 0;
}