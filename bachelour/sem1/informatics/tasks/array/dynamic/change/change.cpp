#include <iostream>
#include <clocale>
using namespace std;

int main() {
    setlocale(LC_ALL, ".65001");

    int n;
    cout << "Введите размер массива: ";
    cin >> n;

    int* a = new int[n];
    cout << "Введите " << n << " элементов: ";
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    int add;
    cout << "Введите элемент для добавления: ";
    cin >> add;

    int* newA = new int[n + 1];
    for (int i = 0; i < n; i++) {
        newA[i] = a[i];
    }
    newA[n] = add;

    delete[] a;
    a = newA;
    n++;

    cout << "После добавления: ";
    for (int i = 0; i < n; i++) cout << a[i] << " ";
    cout << endl;

    int ind;
    cout << "Введите индекс для удаления: ";
    cin >> ind;

    if (ind < 0 || ind >= n) {
        cout << "Неверный индекс!" << endl;
    } else {
        int* newA2 = new int[n - 1];
        int j = 0;
        for (int i = 0; i < n; i++) {
            if (i != ind) {
                newA2[j++] = a[i];
            }
        }

        delete[] a;
        a = newA2;
        n--;

        cout << "После удаления: ";
        for (int i = 0; i < n; i++) cout << a[i] << " ";
        cout << endl;
    }

    delete[] a;
    return 0;
}