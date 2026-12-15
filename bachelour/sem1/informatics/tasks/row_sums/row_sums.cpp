#include <iostream>
#include <iomanip>
#include <clocale>
using namespace std;

int main() {
    setlocale(LC_ALL, ".65001");

    const int ROWS = 2;
    const int COLS = 3;

    int arr[ROWS][COLS];

    cout << "Введите элементы массива 2x3:\n";
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            cout << "arr[" << i << "][" << j << "] = ";
            cin >> arr[i][j];
        }
    }

    // Суммы по строкам
    int sum[ROWS] = {0, 0};
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            sum[i] += arr[i][j];
        }
    }

    // Ровный вывод матрицы
    cout << "\nМатрица:\n";
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            cout << setw(6) << arr[i][j];
        }
        cout << endl;
    }

    // Вывод сумм
    cout << "\nСумма элементов первой строки:  " << sum[0] << endl;
    cout << "Сумма элементов второй строки: " << sum[1] << endl;

    return 0;
}