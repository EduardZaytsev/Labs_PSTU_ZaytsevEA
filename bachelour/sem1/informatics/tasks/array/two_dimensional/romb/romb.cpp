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

    int size = d;              // матрица size x size
    int arr[100][100];

    int c = size / 2;          // центр
    int r = (d - 1) / 2;       // радиус

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            int di = i - c; if (di < 0) di = -di;
            int dj = j - c; if (dj < 0) dj = -dj;
            arr[i][j] = (di + dj <= r) ? 1 : 0;
        }
    }

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            cout << arr[i][j] << " ";
        }
        cout << endl;
    }

    return 0;
}