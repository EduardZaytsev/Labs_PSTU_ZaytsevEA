#include <iostream>
#include <clocale>
using namespace std;

int main() {
    setlocale(LC_ALL, ".65001");

    int n;
    cout << "Размер массива: ";
    cin >> n;

    int* arr = new int[n];
    cout << "Введите элементы: ";
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    // Копия массива, чтобы суммы считались по исходным значениям
    int* copy = new int[n];
    for (int i = 0; i < n; i++) {
        copy[i] = arr[i];
    }

    for (int i = 0; i < n; i++) {
        if (copy[i] % 2 == 0) {
            if (i == 0 || i == n - 1)
                arr[i] = 0;
            else
                arr[i] = copy[i - 1] + copy[i + 1];
        }
    }

    cout << "Результат: ";
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;

    delete[] arr;
    delete[] copy;
    return 0;
}