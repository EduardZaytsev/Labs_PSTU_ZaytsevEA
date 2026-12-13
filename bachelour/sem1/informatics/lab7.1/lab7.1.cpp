#include <iostream>
using namespace std;

// ---------- б) обыкновенная дробь ----------
struct Fraction {
    int num;   // числитель
    int den;   // знаменатель (не 0)
};

// вычитание обыкновенных дробей: a/b - c/d = (a*d - c*b) / (b*d)
Fraction subtract(const Fraction& a, const Fraction& b) {
    Fraction r;
    r.num = a.num * b.den - b.num * a.den;
    r.den = a.den * b.den;
    return r;
}

// ---------- а) десятичные дроби (вещественные) ----------
double subtract(double a, double b) {
    return a - b;
}

// ---------- вывод ----------
void print(const Fraction& f) {
    cout << f.num << "/" << f.den;
}

int main() {
    // а) десятичные дроби
    double x1 = 7.5, x2 = 2.25;
    cout << "Десятичные: " << x1 << " - " << x2 << " = "
         << subtract(x1, x2) << "\n";

    // б) обыкновенные дроби
    Fraction f1 = {3, 4};   // 3/4
    Fraction f2 = {1, 6};   // 1/6
    Fraction r = subtract(f1, f2);

    cout << "Обыкновенные: ";
    print(f1); cout << " - "; print(f2);
    cout << " = "; print(r); cout << "\n";

    // ещё пример: 1/2 - 1/2 = 0/2
    Fraction f3 = {1, 2}, f4 = {1, 2};
    Fraction r2 = subtract(f3, f4);
    cout << "Проверка: ";
    print(f3); cout << " - "; print(f4);
    cout << " = "; print(r2); cout << "\n";

    return 0;
}