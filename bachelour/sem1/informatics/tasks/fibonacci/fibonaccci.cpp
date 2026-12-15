#include <iostream>
using namespace std;

int f(int n) {
    if (n == 0) {
        return 0;
    }
    if (n == 1) {
        return 1;
    }
    return f(n - 1) + f(n - 2);
}

int main() {
    int sum = 0;
    for (int i = 0; i < 10; i++) {
        sum += f(i);
    }
    cout << "Сумма первых 10 чисел Фибоначчи: " << sum << endl;
    return 0;
}