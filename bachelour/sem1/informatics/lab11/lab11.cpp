#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <clocale>
using namespace std;
/* ЧАСТЬ 1. ДИНАМИЧЕСКИЙ ДВУМЕРНЫЙ МАССИВ (ЛАБА 10, ВАРИАНТ 10)
   Удалить строку и столбец с заданными номерами.*/
void print_matrix(int **m, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++)
            cout << m[i][j] << "\t";
        cout << "\n";
    }
}
int **make_matrix(int rows, int cols) {
    int **m = new int*[rows];
    for (int i = 0; i < rows; i++) {
        m[i] = new int[cols];
        for (int j = 0; j < cols; j++)
            m[i][j] = rand() % 100;
    }
    return m;
}
void free_matrix(int **m, int rows) {
    for (int i = 0; i < rows; i++) delete[] m[i];
    delete[] m;
}
/* Возвращает новый массив (rows-1) x (cols-1) без строки row и столбца col.
   Если удаление приводит к пустому массиву — возвращает NULL, new_rows=0,new_cols=0. */
int **remove_row_col(int **m, int rows, int cols, int row, int col,
                     int &new_rows, int &new_cols) {
    new_rows = rows - 1;
    new_cols = cols - 1;
    if (new_rows <= 0 || new_cols <= 0) return NULL;
    int **res = new int*[new_rows];
    int ri = 0;
    for (int i = 0; i < rows; i++) {
        if (i == row) continue;
        res[ri] = new int[new_cols];
        int rj = 0;
        for (int j = 0; j < cols; j++) {
            if (j == col) continue;
            res[ri][rj++] = m[i][j];
        }
        ri++;
    }
    return res;
}

/* ======================================================================
   ЧАСТЬ 2. ОДНОНАПРАВЛЕННЫЙ СПИСОК
   ====================================================================== */

struct Node1 {
    int key;
    Node1 *next;
};

Node1* create_empty1() { return NULL; }

void append1(Node1 *&head, int key) {
    Node1 *p = new Node1{key, NULL};
    if (head == NULL) { head = p; return; }
    Node1 *cur = head;
    while (cur->next) cur = cur->next;
    cur->next = p;
}

void prepend1(Node1 *&head, int key) {
    Node1 *p = new Node1{key, head};
    head = p;
}

void insert_at1(Node1 *&head, int pos, int key) {
    if (pos <= 0 || head == NULL) { prepend1(head, key); return; }

    Node1 *cur = head;
    int i = 0;
    while (cur->next && i < pos - 1) { cur = cur->next; i++; }
    Node1 *p = new Node1{key, cur->next};
    cur->next = p;
}

/* вставка перед элементом с заданным значением (поиск по значению) */
void insert_before_value1(Node1 *&head, int target, int key) {
    if (head == NULL) return;
    if (head->key == target) { prepend1(head, key); return; }

    Node1 *cur = head;
    while (cur->next && cur->next->key != target) cur = cur->next;
    if (cur->next) {
        Node1 *p = new Node1{key, cur->next};
        cur->next = p;
    }
}

/* вставка после элемента с заданным значением */
void insert_after_value1(Node1 *&head, int target, int key) {
    Node1 *cur = head;
    while (cur && cur->key != target) cur = cur->next;
    if (cur) {
        Node1 *p = new Node1{key, cur->next};
        cur->next = p;
    }
}

/* удаление k элементов начиная с индекса start */
void remove_k_from_index1(Node1 *&head, int start, int k) {
    if (head == NULL || start < 0 || k <= 0) return;

    /* идём до элемента перед start */
    Node1 *prev = NULL, *cur = head;
    int i = 0;
    while (cur && i < start) { prev = cur; cur = cur->next; i++; }

    for (int j = 0; j < k && cur; j++) {
        Node1 *tmp = cur;
        cur = cur->next;
        delete tmp;
    }

    if (prev) prev->next = cur;
    else      head = cur;
}

/* сортировка вставками по возрастанию (переставляем значения) */
void sort_asc1(Node1 *head) {
    if (head == NULL) return;
    for (Node1 *i = head->next; i != NULL; i = i->next) {
        int key = i->key;
        Node1 *j = head;
        Node1 *prev = NULL;
        while (j != i && j->key <= key) { prev = j; j = j->next; }
        if (j != i) {
            /* сдвиг значений от j до i вправо */
            Node1 *p = j;
            while (p != i) {
                Node1 *q = p->next;
                p->key = q->key;
                p = q;
            }
            j->key = key;
        }
    }
}

void sort_desc1(Node1 *head) {
    if (head == NULL) return;
    for (Node1 *i = head->next; i != NULL; i = i->next) {
        int key = i->key;
        Node1 *j = head;
        while (j != i && j->key >= key) j = j->next;
        if (j != i) {
            Node1 *p = j;
            while (p != i) {
                Node1 *q = p->next;
                p->key = q->key;
                p = q;
            }
            j->key = key;
        }
    }
}

void print_list1(Node1 *head) {
    if (!head) { cout << "(пустой)\n"; return; }
    for (Node1 *p = head; p; p = p->next) cout << p->key << " ";
    cout << "\n";
}

void destroy1(Node1 *&head) {
    while (head) {
        Node1 *p = head;
        head = head->next;
        delete p;
    }
}

/* ======================================================================
   ЧАСТЬ 3. ДВУНАПРАВЛЕННЫЙ СПИСОК
   ====================================================================== */

struct Node2 {
    int key;
    Node2 *prev, *next;
};

void append2(Node2 *&head, Node2 *&tail, int key) {
    Node2 *p = new Node2{key, tail, NULL};
    if (tail) tail->next = p; else head = p;
    tail = p;
}

void prepend2(Node2 *&head, Node2 *&tail, int key) {
    Node2 *p = new Node2{key, NULL, head};
    if (head) head->prev = p; else tail = p;
    head = p;
}

void insert_at2(Node2 *&head, Node2 *&tail, int pos, int key) {
    if (pos <= 0 || head == NULL) { prepend2(head, tail, key); return; }
    Node2 *cur = head;
    int i = 0;
    while (cur->next && i < pos - 1) { cur = cur->next; i++; }
    Node2 *p = new Node2{key, cur, cur->next};
    if (cur->next) cur->next->prev = p; else tail = p;
    cur->next = p;
}

void insert_before_value2(Node2 *&head, Node2 *&tail, int target, int key) {
    Node2 *cur = head;
    while (cur && cur->key != target) cur = cur->next;
    if (!cur) return;
    if (cur == head) { prepend2(head, tail, key); return; }
    Node2 *p = new Node2{key, cur->prev, cur};
    cur->prev->next = p;
    cur->prev = p;
}

void insert_after_value2(Node2 *&head, Node2 *&tail, int target, int key) {
    Node2 *cur = head;
    while (cur && cur->key != target) cur = cur->next;
    if (!cur) return;
    if (cur == tail) { append2(head, tail, key); return; }
    Node2 *p = new Node2{key, cur, cur->next};
    cur->next->prev = p;
    cur->next = p;
}

void remove_k_from_index2(Node2 *&head, Node2 *&tail, int start, int k) {
    if (!head || start < 0 || k <= 0) return;
    Node2 *cur = head;
    int i = 0;
    while (cur && i < start) { cur = cur->next; i++; }

    for (int j = 0; j < k && cur; j++) {
        Node2 *next = cur->next;
        if (cur->prev) cur->prev->next = next;
        else           head = next;
        if (next)      next->prev = cur->prev;
        else           tail = cur->prev;
        delete cur;
        cur = next;
    }
}

void sort_asc2(Node2 *&head, Node2 *&tail) {
    if (!head) return;
    for (Node2 *i = head->next; i != NULL; i = i->next) {
        int key = i->key;
        Node2 *j = head;
        while (j != i && j->key <= key) j = j->next;
        if (j != i) {
            Node2 *p = j;
            while (p != i) { p->key = p->next->key; p = p->next; }
            p->key = key;
        }
    }
}

void sort_desc2(Node2 *&head, Node2 *&tail) {
    if (!head) return;
    for (Node2 *i = head->next; i != NULL; i = i->next) {
        int key = i->key;
        Node2 *j = head;
        while (j != i && j->key >= key) j = j->next;
        if (j != i) {
            Node2 *p = j;
            while (p != i) { p->key = p->next->key; p = p->next; }
            p->key = key;
        }
    }
}

void print_list2(Node2 *head) {
    if (!head) { cout << "(пустой)\n"; return; }
    for (Node2 *p = head; p; p = p->next) cout << p->key << " ";
    cout << "\n";
}

void destroy2(Node2 *&head, Node2 *&tail) {
    Node2 *p = head;
    while (p) {
        Node2 *n = p->next;
        delete p;
        p = n;
    }
    head = tail = NULL;
}

/* ======================================================================
   СТЕК И ОЧЕРЕДЬ (как абстрактные типы на базе однонаправленного списка)
   ====================================================================== */

/* Стек: push/pop через начало списка */
void stack_push(Node1 *&head, int key) { prepend1(head, key); }
int  stack_pop(Node1 *&head) {
    if (!head) return -1;
    int v = head->key;
    Node1 *p = head; head = head->next; delete p;
    return v;
}

/* Очередь: push в конец, pop из начала */
void queue_push(Node1 *&head, int key) { append1(head, key); }
int  queue_pop(Node1 *&head) {
    if (!head) return -1;
    int v = head->key;
    Node1 *p = head; head = head->next; delete p;
    return v;
}

/* ======================================================================
   MAIN
   ====================================================================== */

int main() {
    setlocale(LC_ALL, ".65001");
    srand((unsigned)time(NULL));

    /* ---------- 1. ДИНАМИЧЕСКИЙ МАССИВ (ЛАБА 10) ---------- */
    cout << "========== ЛАБА 10: ДИНАМИЧЕСКИЙ МАССИВ ==========\n";
    int rows, cols;
    cout << "Введите размеры матрицы (строки столбцы): ";
    cin >> rows >> cols;

    int **matr = make_matrix(rows, cols);
    cout << "\nИсходная матрица:\n";
    print_matrix(matr, rows, cols);

    int row, col;
    cout << "\nВведите номер удаляемой строки и столбца (с 0): ";
    cin >> row >> col;

    int nr = 0, nc = 0;
    int **res = remove_row_col(matr, rows, cols, row, col, nr, nc);

    if (res) {
        cout << "\nМатрица после удаления:\n";
        print_matrix(res, nr, nc);
        free_matrix(res, nr);
    } else {
        cout << "\nПосле удаления матрица пуста.\n";
    }
    free_matrix(matr, rows);

    /* ---------- 2. ОДНОНАПРАВЛЕННЫЙ СПИСОК ---------- */
    cout << "\n========== ОДНОНАПРАВЛЕННЫЙ СПИСОК ==========\n";
    Node1 *head1 = create_empty1();

    cout << "Создание: добавляем 10, 20, 30, 40\n";
    append1(head1, 10); append1(head1, 20);
    append1(head1, 30); append1(head1, 40);
    cout << "Список: "; print_list1(head1);

    cout << "\nДобавить в начало 5:\n";  prepend1(head1, 5);
    cout << "Список: "; print_list1(head1);

    cout << "Добавить в конец 50:\n";    append1(head1, 50);
    cout << "Список: "; print_list1(head1);

    cout << "Добавить по индексу 2 значение 15:\n"; insert_at1(head1, 2, 15);
    cout << "Список: "; print_list1(head1);

    cout << "Добавить перед элементом 30 значение 25:\n";
    insert_before_value1(head1, 30, 25);
    cout << "Список: "; print_list1(head1);

    cout << "Добавить после элемента 20 значение 22:\n";
    insert_after_value1(head1, 20, 22);
    cout << "Список: "; print_list1(head1);

    cout << "Удалить 3 элемента с индекса 2:\n";
    remove_k_from_index1(head1, 2, 3);
    cout << "Список: "; print_list1(head1);

    cout << "Сортировка по возрастанию:\n";
    sort_asc1(head1);
    cout << "Список: "; print_list1(head1);

    cout << "Сортировка по убыванию:\n";
    sort_desc1(head1);
    cout << "Список: "; print_list1(head1);

    destroy1(head1);
    cout << "Список уничтожен: "; print_list1(head1);

    /* ---------- 3. ДВУНАПРАВЛЕННЫЙ СПИСОК ---------- */
    cout << "\n========== ДВУНАПРАВЛЕННЫЙ СПИСОК ==========\n";
    Node2 *head2 = NULL, *tail2 = NULL;

    cout << "Создание: добавляем 10, 20, 30, 40\n";
    append2(head2, tail2, 10); append2(head2, tail2, 20);
    append2(head2, tail2, 30); append2(head2, tail2, 40);
    cout << "Список: "; print_list2(head2);

    cout << "\nДобавить в начало 5:\n";  prepend2(head2, tail2, 5);
    cout << "Список: "; print_list2(head2);

    cout << "Добавить в конец 50:\n";    append2(head2, tail2, 50);
    cout << "Список: "; print_list2(head2);

    cout << "Добавить по индексу 2 значение 15:\n";
    insert_at2(head2, tail2, 2, 15);
    cout << "Список: "; print_list2(head2);

    cout << "Добавить перед элементом 30 значение 25:\n";
    insert_before_value2(head2, tail2, 30, 25);
    cout << "Список: "; print_list2(head2);

    cout << "Добавить после элемента 20 значение 22:\n";
    insert_after_value2(head2, tail2, 20, 22);
    cout << "Список: "; print_list2(head2);

    cout << "Удалить 3 элемента с индекса 2:\n";
    remove_k_from_index2(head2, tail2, 2, 3);
    cout << "Список: "; print_list2(head2);

    cout << "Сортировка по возрастанию:\n";
    sort_asc2(head2, tail2);
    cout << "Список: "; print_list2(head2);

    cout << "Сортировка по убыванию:\n";
    sort_desc2(head2, tail2);
    cout << "Список: "; print_list2(head2);

    destroy2(head2, tail2);
    cout << "Список уничтожен: "; print_list2(head2);

    /* ---------- 4. СТЕК И ОЧЕРЕДЬ ---------- */
    cout << "\n========== СТЕК И ОЧЕРЕДЬ ==========\n";

    Node1 *stack = create_empty1();
    cout << "Стек: push 1 2 3\n";
    stack_push(stack, 1); stack_push(stack, 2); stack_push(stack, 3);
    cout << "Стек: "; print_list1(stack);
    cout << "pop: " << stack_pop(stack) << "\n";
    cout << "Стек: "; print_list1(stack);
    destroy1(stack);

    Node1 *queue = create_empty1();
    cout << "\nОчередь: push 1 2 3\n";
    queue_push(queue, 1); queue_push(queue, 2); queue_push(queue, 3);
    cout << "Очередь: "; print_list1(queue);
    cout << "pop: " << queue_pop(queue) << "\n";
    cout << "Очередь: "; print_list1(queue);
    destroy1(queue);

    return 0;
}