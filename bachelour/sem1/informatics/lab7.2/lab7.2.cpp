#include <iostream>
using namespace std;

// Проверка: является ли n точным квадратом (n >= 1)
bool isPerfectSquare(int n) {
    if (n < 1) return false;
    for (int i = 1; i * i <= n; i++)
        if (i * i == n) return true;
    return false;
}

// Первый параметр k — количество следующих чисел.
// Остальные — сами числа (переменный список).
int kvadr(int k, ...) {
    int count = 0;
    int* p = &k;              // указатель на первый параметр
    for (int i = 0; i < k; i++) {
        int value = *(++p);   // переходим к следующему параметру
        if (isPerfectSquare(value)) count++;
    }
    return count;
}

int main() {
    // 3 параметра
    cout << "kvadr(3, 4, 7, 9)          = "
         << kvadr(3, 4, 7, 9) << "\n";          // 4 и 9 -> 2

    // 7 параметров
    cout << "kvadr(7, 1, 2, 3, 4, 5, 9, 16) = "
         << kvadr(7, 1, 2, 3, 4, 5, 9, 16) << "\n";  // 1,4,9,16 -> 4

    // 11 параметров
    cout << "kvadr(11, 1,2,3,4,5,6,7,8,9,10,25) = "
         << kvadr(11, 1,2,3,4,5,6,7,8,9,10,25) << "\n"; // 1,4,9,25 -> 4

    return 0;
}