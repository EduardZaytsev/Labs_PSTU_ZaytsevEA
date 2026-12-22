#include <iostream>
#include <cmath>
#include <cstdarg>
using namespace std;

/* ============================================================
   1. Функция с умалчиваемыми параметрами (структурированный тип)
   Вариант 10: вычисление и печать расстояния от точки (x1, y1)
   до центра координат.
   ============================================================ */
struct Point {
    double x;
    double y;
};

double distance_to_origin(Point p = {0.0, 0.0}, bool print = true) {
    double d = sqrt(p.x * p.x + p.y * p.y);
    if (print)
        cout << "Расстояние от точки (" << p.x << ", " << p.y
             << ") до центра координат = " << d << endl;
    return d;
}

/* ============================================================
   2. Функция с переменным числом параметров
   Вариант 10: среднее арифметическое элементов, стоящих
   на нечётных местах (1-й, 3-й, 5-й ... считая с 1).
   Конец списка — по количеству (первый параметр count).
   ============================================================ */
double avg_odd_positions(int count, ...) {
    va_list args;
    va_start(args, count);
    double sum = 0.0;
    int n = 0;
    for (int i = 1; i <= count; i++) {
        double val = va_arg(args, double);
        if (i % 2 == 1) {   /* нечётное место */
            sum += val;
            n++;
        }
    }
    va_end(args);
    return (n == 0) ? 0.0 : sum / n;
}

/* ============================================================
   3. Перегруженные функции
   Вариант 10: удаление элемента с заданным номером из
   динамического массива.
   Перегрузка для char, int, double (по методичке п.4).
   ============================================================ */
char* remove_element(char *arr, int n, int pos, int &new_n) {
    new_n = n - 1;
    char *res = new char[new_n > 0 ? new_n : 1];
    int k = 0;
    for (int i = 0; i < n; i++) {
        if (i != pos) res[k++] = arr[i];
    }
    return res;
}

int* remove_element(int *arr, int n, int pos, int &new_n) {
    new_n = n - 1;
    int *res = new int[new_n > 0 ? new_n : 1];
    int k = 0;
    for (int i = 0; i < n; i++) {
        if (i != pos) res[k++] = arr[i];
        
    }
    return res;
}

double* remove_element(double *arr, int n, int pos, int &new_n) {
    new_n = n - 1;
    double *res = new double[new_n > 0 ? new_n : 1];
    int k = 0;
    for (int i = 0; i < n; i++) {
        if (i != pos) res[k++] = arr[i];
    }
    return res;
}

/* ============================================================
   4. Шаблон функции вместо перегруженных
   Инстанцируется для char, int, double (по методичке п.5).
   ============================================================ */
template <typename T>
T* remove_element_t(T *arr, int n, int pos, int &new_n) {
    new_n = n - 1;
    T *res = new T[new_n > 0 ? new_n : 1];
    int k = 0;
    for (int i = 0; i < n; i++) {
        if (i != pos) res[k++] = arr[i];
    }
    return res;
}

/* ============================================================
   5. Решение уравнения методом итераций
   Вариант 10: 0.1*x^2 - x*ln(x) = 0
   Отрезок [1; 2], точное значение ≈ 1.1183.
   Две функции: F(x) — уравнение, solve_iteration — метод.
   F передаётся в solve_iteration через указатель.
   ============================================================ */
typedef double (*Func)(double);

double F(double x) {
    return 0.1 * x * x - x * log(x);
}

/* Приведение к виду x = f(x): f(x) = x - lambda*F(x) */
double f_iter(double x) {
    const double lambda = -0.5;
    return x - lambda * F(x);
}

double solve_iteration(Func f, double a, double b, double eps) {
    double x = (a + b) / 2.0;
    double x_prev;
    int iter = 0;

    cout << "  Начальное приближение x0 = (a+b)/2 = " << x << "\n";
    cout << "  Точность eps = " << eps << "\n\n";
    cout << "  Итерация |        x          |   |x - x_prev|  \n";
    cout << "  ---------+-------------------+-----------------\n";

    do {
        x_prev = x;
        x = f(x_prev);
        iter++;
        cout << "  " << iter << "\t   | " << x << "\t| "
             << fabs(x - x_prev) << "\n";
    } while (fabs(x - x_prev) > eps);

    cout << "\n  Сошлось за " << iter << " итераций.\n";
    return x;
}

/* ============================================================
   main — демонстрация всех частей
   ============================================================ */
int main() {
    setlocale(LC_ALL, ".65001");

    /* ---------- 1. Функция с умалчиваемыми параметрами ---------- */
    cout << "=== 1. Функция с умалчиваемыми параметрами ===\n";
    Point p1 = {3.0, 4.0};
    cout << "Вызов с явными параметрами:\n";
    distance_to_origin(p1, true);

    cout << "\nВызов с опущенными параметрами (0, 0, true):\n";
    distance_to_origin();

    cout << "\nЧасть параметров явно, часть опущена (p1):\n";
    distance_to_origin(p1);

    /* ---------- 2. Функция с переменным числом параметров ---------- */
    cout << "\n=== 2. Функция с переменным числом параметров ===\n";
    cout << "avg_odd_positions(4, 1.0, 2.0, 3.0, 4.0) = "
         << avg_odd_positions(4, 1.0, 2.0, 3.0, 4.0) << endl;
    cout << "avg_odd_positions(6, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0) = "
         << avg_odd_positions(6, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0) << endl;
    cout << "avg_odd_positions(3, 10.0, 20.0, 30.0) = "
         << avg_odd_positions(3, 10.0, 20.0, 30.0) << endl;

    /* ---------- 3. Перегруженные функции ---------- */
    cout << "\n=== 3. Перегруженные функции ===\n";

    int n_int = 5;
    int *arr_int = new int[n_int]{1, 2, 3, 4, 5};
    int new_n;
    cout << "int-массив: ";
    for (int i = 0; i < n_int; i++) cout << arr_int[i] << " ";
    cout << "\nУдаляем элемент с номером 2 (значение 3):\n";
    int *res_int = remove_element(arr_int, n_int, 2, new_n);
    cout << "Результат: ";
    for (int i = 0; i < new_n; i++) cout << res_int[i] << " ";
    cout << endl;
    delete[] arr_int;
    delete[] res_int;

    double *arr_dbl = new double[4]{1.5, 2.5, 3.5, 4.5};
    cout << "\ndouble-массив: ";
    for (int i = 0; i < 4; i++) cout << arr_dbl[i] << " ";
    cout << "\nУдаляем элемент с номером 1 (значение 2.5):\n";
    double *res_dbl = remove_element(arr_dbl, 4, 1, new_n);
    cout << "Результат: ";
    for (int i = 0; i < new_n; i++) cout << res_dbl[i] << " ";
    cout << endl;
    delete[] arr_dbl;
    delete[] res_dbl;

    char *arr_ch = new char[5]{'a', 'b', 'c', 'd', 'e'};
    cout << "\nchar-массив: ";
    for (int i = 0; i < 5; i++) cout << arr_ch[i] << " ";
    cout << "\nУдаляем элемент с номером 0 (значение 'a'):\n";
    char *res_ch = remove_element(arr_ch, 5, 0, new_n);
    cout << "Результат: ";
    for (int i = 0; i < new_n; i++) cout << res_ch[i] << " ";
    cout << endl;
    delete[] arr_ch;
    delete[] res_ch;

    /* ---------- 4. Шаблон функции ---------- */
    cout << "\n=== 4. Шаблон функции ===\n";

    int *arr_t = new int[4]{10, 20, 30, 40};
    cout << "int-массив: ";
    for (int i = 0; i < 4; i++) cout << arr_t[i] << " ";
    cout << "\nУдаляем элемент с номером 0 (значение 10):\n";
    int *res_t = remove_element_t(arr_t, 4, 0, new_n);
    cout << "Результат: ";
    for (int i = 0; i < new_n; i++) cout << res_t[i] << " ";
    cout << endl;
    delete[] arr_t;
    delete[] res_t;

    double d_arr[3] = {0.5, 1.5, 2.5};
    cout << "\ndouble-массив: ";
    for (int i = 0; i < 3; i++) cout << d_arr[i] << " ";
    cout << "\nУдаляем элемент с номером 1 (значение 1.5):\n";
    double *res_td = remove_element_t(d_arr, 3, 1, new_n);
    cout << "Результат: ";
    for (int i = 0; i < new_n; i++) cout << res_td[i] << " ";
    cout << endl;
    delete[] res_td;

    char ch_arr[4] = {'x', 'y', 'z', 'w'};
    cout << "\nchar-массив: ";
    for (int i = 0; i < 4; i++) cout << ch_arr[i] << " ";
    cout << "\nУдаляем элемент с номером 2 (значение 'z'):\n";
    char *res_tc = remove_element_t(ch_arr, 4, 2, new_n);
    cout << "Результат: ";
    for (int i = 0; i < new_n; i++) cout << res_tc[i] << " ";
    cout << endl;
    delete[] res_tc;

    /* ---------- 5. Решение уравнения методом итераций ---------- */
    cout << "\n=== 5. Решение уравнения 0.1*x^2 - x*ln(x) = 0 "
            "методом итераций ===\n";
    cout << "Отрезок: [1; 2]\n";

    double eps = 0.001;   /* точность не менее 0.001 (п.7) */
    double root = solve_iteration(f_iter, 1.0, 2.0, eps);

    cout << "Найденный корень: " << root << endl;
    cout << "Проверка F(root) = " << F(root) << endl;
    cout << "Точное значение (по заданию): 1.1183\n";
    cout << "Отклонение от точного: " << fabs(root - 1.1183) << endl;

    return 0;
}