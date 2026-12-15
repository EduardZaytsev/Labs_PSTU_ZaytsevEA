#include <iostream>
#include <clocale>
using namespace std;

int main() {
    setlocale(LC_ALL, ".65001");

    int d;
    do {
        cout << "Диагональ ромба (нечётное): ";
        cin >> d;
        if (d % 2 == 0 || d < 1 || d > 99)
            cout << "Нужно нечётное число. Повторите ввод.\n";
    } while (d % 2 == 0 || d < 1 || d > 99);

    int c = d / 2;
    int r = (d - 1) / 2;

    for (int i = 0; i < d; i++) {
        int di = i - c; if (di < 0) di = -di;
        for (int j = 0; j < d; j++) {
            int dj = j - c; if (dj < 0) dj = -dj;
            cout << ((di + dj == r) ? 1 : 0) << " ";
        }
        cout << endl;
    }
    return 0;
}