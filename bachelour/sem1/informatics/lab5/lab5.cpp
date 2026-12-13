#include <iostream>
#include <clocale>
using namespace std;

// Функция проверки наличия отрицательных элементов в строке
bool hasNegative(int* row, int m)
{
    for (int j = 0; j < m; ++j)
    {
        if (row[j] < 0)
            return true;
    }
    return false;
}

// Функция обмена двух строк двумерного массива
void swapRows(int** arr, int m, int r1, int r2)
{
    for (int j = 0; j < m; ++j)
    {
        int tmp = arr[r1][j];
        arr[r1][j] = arr[r2][j];
        arr[r2][j] = tmp;
    }
}

// Функция заполнения строки нулями
void zeroRow(int* row, int m)
{
    for (int j = 0; j < m; ++j)
    {
        row[j] = 0;
    }
}

int main()
{
    setlocale(LC_ALL, ".65001");
    srand(12345);

    const int N = 5;
    const int M = 6;

    // Создание двумерного динамического массива
    int** arr = new int*[N];
    for (int i = 0; i < N; ++i)
    {
        arr[i] = new int[M];
    }

    // Заполнение массива случайными числами
    for (int i = 0; i < N; ++i)
    {
        for (int j = 0; j < M; ++j)
        {
            arr[i][j] = rand() % 100 - 50;
        }
    }

    // Вывод исходного массива
    cout << "Исходный массив (" << N << "x" << M << "):\n";
    for (int i = 0; i < N; ++i)
    {
        for (int j = 0; j < M; ++j)
        {
            cout << arr[i][j] << "\t";
        }
        cout << "\n";
    }
    cout << "\n";

    // Удаление строк с отрицательными элементами
    int last = N - 1; // индекс последней "живой" строки
    for (int i = 0; i <= last; ++i)
    {
        bool b = hasNegative(arr[i], M);
        if (b)
        {
            // Обмен с последней строкой
            if (i != last)
            {
                swapRows(arr, M, i, last);
            }
            // Обнуление удалённой строки (перенос в конец)
            zeroRow(arr[last], M);
            --last; // уменьшаем границу "живых" строк
            --i;    // повторно проверяем строку, пришедшую на место i
        }
    }

    // Вывод массива после удаления
    cout << "После удаления строк с отрицательными элементами:\n";
    for (int i = 0; i < N; ++i)
    {
        for (int j = 0; j < M; ++j)
        {
            cout << arr[i][j] << "\t";
        }
        cout << "\n";
    }
    cout << "\n";

    // Освобождение памяти
    for (int i = 0; i < N; ++i)
    {
        delete[] arr[i];
    }
    delete[] arr;

    return 0;
}