#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    int n, m;
    printf("Введите количество строк n: ");
    scanf("%d", &n);
    printf("Введите количество столбцов m: ");
    scanf("%d", &m);

    if (n <= 0 || m <= 0) {
        printf("Размеры должны быть положительными\n");
        return 1;
    }

    /* --- 1. Выделение памяти под исходный массив n x m --- */
    int **matr = (int **)malloc(n * sizeof(int *));
    if (!matr) {
        printf("Ошибка выделения памяти\n");
        return 1;
    }
    for (int i = 0; i < n; i++) {
        matr[i] = (int *)malloc(m * sizeof(int));
        if (!matr[i]) {
            printf("Ошибка выделения памяти\n");
            for (int k = 0; k < i; k++) free(matr[k]);
            free(matr);
            return 1;
        }
    }

    /* --- 2. Заполнение случайными числами --- */
    srand((unsigned)time(NULL));
    printf("\nИсходный массив %dx%d:\n", n, m);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            matr[i][j] = rand() % 100;
            printf("%4d", matr[i][j]);
        }
        printf("\n");
    }

    /* --- 3. Ввод номеров удаляемых строки и столбца --- */
    int row, col;
    printf("\nВведите номер удаляемой строки (0..%d): ", n - 1);
    scanf("%d", &row);
    printf("Введите номер удаляемого столбца (0..%d): ", m - 1);
    scanf("%d", &col);

    if (row < 0 || row >= n || col < 0 || col >= m) {
        printf("Некорректный номер строки или столбца\n");
        for (int i = 0; i < n; i++) free(matr[i]);
        free(matr);
        return 1;
    }

    /* --- 4. Формирование нового массива (n-1) x (m-1) --- */
    int new_n = n - 1;
    int new_m = m - 1;

    int **res = NULL;
    if (new_n > 0 && new_m > 0) {
        res = (int **)malloc(new_n * sizeof(int *));
        if (!res) {
            printf("Ошибка выделения памяти\n");
            for (int i = 0; i < n; i++) free(matr[i]);
            free(matr);
            return 1;
        }
        for (int i = 0; i < new_n; i++) {
            res[i] = (int *)malloc(new_m * sizeof(int));
            if (!res[i]) {
                printf("Ошибка выделения памяти\n");
                for (int k = 0; k < i; k++) free(res[k]);
                free(res);
                for (int k = 0; k < n; k++) free(matr[k]);
                free(matr);
                return 1;
            }
        }

        /* Копируем элементы, пропуская строку row и столбец col */
        int ri = 0;
        for (int i = 0; i < n; i++) {
            if (i == row) continue;
            int rj = 0;
            for (int j = 0; j < m; j++) {
                if (j == col) continue;
                res[ri][rj] = matr[i][j];
                rj++;
            }
            ri++;
        }
    }

    /* --- 5. Вывод результата --- */
    if (new_n > 0 && new_m > 0) {
        printf("\nМассив после удаления строки %d и столбца %d:\n", row, col);
        for (int i = 0; i < new_n; i++) {
            for (int j = 0; j < new_m; j++)
                printf("%4d", res[i][j]);
            printf("\n");
        }
    } else {
        printf("\nПосле удаления массив пуст (размер 0x0)\n");
    }

    /* --- 6. Освобождение памяти --- */
    for (int i = 0; i < n; i++) free(matr[i]);
    free(matr);

    if (res) {
        for (int i = 0; i < new_n; i++) free(res[i]);
        free(res);
    }

    return 0;
}