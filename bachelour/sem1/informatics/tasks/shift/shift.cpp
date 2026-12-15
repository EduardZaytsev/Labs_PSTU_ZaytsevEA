#include <iostream>
using namespace std;

int main() {
    int n, k;
    cout << "Введите размер массива: ";
    cin >> n;
    int a[100], res[100];
    cout << "Введите " << n << " элементов: ";
    for(int i = 0; i < n; i++) {
        cin >> a[i];
    }
    cout << "Введите сдвиг k: ";
    cin >> k;
    k = k % n;
    for(int i = 0; i < n; i++) {
        res[(i - k + n) % n] = a[i];
    }
    cout << "Результат: ";
    for(int i = 0; i < n; i++) {
        cout << res[i] << " ";
    }
    cout << endl;
    return 0;
}