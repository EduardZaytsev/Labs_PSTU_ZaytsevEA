#include <iostream>
#include <fstream>
using namespace std;

/* ============================================================
   ОЧЕРЕДЬ на основе однонаправленного списка (FIFO)
   ============================================================ */
struct QueueNode {
    int key;
    QueueNode *next;
};

struct Queue {
    QueueNode *head;   // голова (из неё удаляем)
    QueueNode *tail;   // хвост (в него добавляем)
    int size;
};

/* Создание пустой очереди */
Queue* create_empty() {
    Queue *q = new Queue;
    q->head = q->tail = NULL;
    q->size = 0;
    return q;
}

/* Печать очереди. Если пуст — "Очередь пустая" */
void print_queue(Queue *q) {
    if (q->head == NULL) { cout << "Очередь пустая\n"; return; }
    QueueNode *p = q->head;
    cout << "(голова) ";
    while (p != NULL) { cout << p->key << " "; p = p->next; }
    cout << "(хвост)\n";
}

/* enqueue — добавить в хвост */
void enqueue(Queue *q, int key) {
    QueueNode *p = new QueueNode;
    p->key = key;
    p->next = NULL;
    if (q->tail) q->tail->next = p;
    else         q->head = p;
    q->tail = p;
    q->size++;
}

/* dequeue — удалить из головы, вернуть ключ (или -1, если пусто) */
int dequeue(Queue *q) {
    if (q->head == NULL) return -1;
    QueueNode *p = q->head;
    int key = p->key;
    q->head = p->next;
    if (q->head == NULL) q->tail = NULL;
    delete p;
    q->size--;
    return key;
}

/* Создание очереди из n элементов, ввод с клавиатуры */
void create_queue(Queue *q, int n) {
    for (int i = 0; i < n; i++) {
        int key;
        cout << "  Элемент " << (i + 1) << ": ";
        cin >> key;
        enqueue(q, key);
    }
}

/* ============================================================
   1) Добавить элемент в начало (в голову)
   ============================================================ */
void add_front(Queue *q, int key) {
    QueueNode *p = new QueueNode;
    p->key = key;
    p->next = q->head;
    q->head = p;
    if (q->tail == NULL) q->tail = p;
    q->size++;
}

/* ============================================================
   2) Добавить элемент в конец (в хвост)
   ============================================================ */
void add_back(Queue *q, int key) {
    enqueue(q, key);
}

/* ============================================================
   3) Добавить элемент по заданному индексу (0 — в голову)
   ============================================================ */
void insert_at(Queue *q, int pos, int key) {
    if (pos <= 0) { add_front(q, key); return; }

    Queue left, right;
    left.head = left.tail = NULL; left.size = 0;
    right.head = right.tail = NULL; right.size = 0;

    int i = 0;
    while (i < pos && q->head != NULL) {
        enqueue(&left, dequeue(q));
        i++;
    }
    while (q->head != NULL)
        enqueue(&right, dequeue(q));

    while (left.head != NULL)  enqueue(q, dequeue(&left));
    enqueue(q, key);
    while (right.head != NULL) enqueue(q, dequeue(&right));
}

/* ============================================================
   4) Добавить элемент ПЕРЕД КАЖДЫМ элементом со значением target
   ============================================================ */
void insert_before_value(Queue *q, int target, int key) {
    Queue tmp;
    tmp.head = tmp.tail = NULL; tmp.size = 0;

    while (q->head != NULL) {
        int v = dequeue(q);
        if (v == target)
            enqueue(&tmp, key);   /* вставляем key перед target */
        enqueue(&tmp, v);
    }
    /* возвращаем всё обратно */
    while (tmp.head != NULL)
        enqueue(q, dequeue(&tmp));
}

/* ============================================================
   5) Добавить элемент ПОСЛЕ КАЖДОГО элемента со значением target
   ============================================================ */
void insert_after_value(Queue *q, int target, int key) {
    Queue tmp;
    tmp.head = tmp.tail = NULL; tmp.size = 0;

    while (q->head != NULL) {
        int v = dequeue(q);
        enqueue(&tmp, v);
        if (v == target)
            enqueue(&tmp, key);   /* вставляем key после target */
    }
    while (tmp.head != NULL)
        enqueue(q, dequeue(&tmp));
}

/* ============================================================
   6) Удалить k элементов начиная с заданного индекса (включая этот)
   ============================================================ */
void remove_k_from_index(Queue *q, int start, int k) {
    if (k <= 0 || q->head == NULL) return;

    Queue tmp;
    tmp.head = tmp.tail = NULL; tmp.size = 0;

    /* пропускаем start элементов */
    int i = 0;
    while (i < start && q->head != NULL) {
        enqueue(&tmp, dequeue(q));
        i++;
    }
    /* удаляем k элементов */
    for (int j = 0; j < k && q->head != NULL; j++)
        dequeue(q);

    /* возвращаем пропущенные */
    while (tmp.head != NULL)
        enqueue(q, dequeue(&tmp));
}

/* ============================================================
   7) Добавить k элементов начиная с заданного индекса (включая этот)
   ============================================================ */
void add_k_from_index(Queue *q, int start, int k) {
    for (int j = 0; j < k; j++) {
        int key;
        cout << "  Введите ключ " << (j + 1) << "-го из " << k << ": ";
        cin >> key;
        insert_at(q, start + j, key);
    }
}

/* ============================================================
   8) Сортировка методом вставки (пошаговый вывод)
   Очередь не поддерживает произвольный доступ, поэтому:
   1) извлекаем все элементы в массив;
   2) сортируем массив вставками;
   3) заливаем обратно в очередь.
   ============================================================ */
void sort_insertion(Queue *q) {
    if (q->size <= 1) return;

    int n = q->size;
    int *arr = new int[n];

    for (int i = 0; i < n; i++)
        arr[i] = dequeue(q);

    /* Сортировка вставками с пошаговым выводом */
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;

        cout << "  Шаг: ";
        for (int k = 0; k < n; k++) cout << arr[k] << " ";
        cout << "\n";
    }

    /* Заливаем обратно в очередь */
    for (int i = 0; i < n; i++)
        enqueue(q, arr[i]);

    delete[] arr;
}

/* ============================================================
   9) Удалить k элементов из конца (с хвоста)
   В классической очереди удаление только из головы, поэтому
   перекладываем keep = size - k элементов в tmp, удаляем k из q,
   возвращаем keep обратно.
   ============================================================ */
void delete_from_end(Queue *q, int k) {
    if (k <= 0 || q->head == NULL) return;
    if (k > q->size) k = q->size;

    int keep = q->size - k;
    Queue tmp;
    tmp.head = tmp.tail = NULL; tmp.size = 0;

    for (int i = 0; i < keep; i++)
        enqueue(&tmp, dequeue(q));

    while (q->head != NULL)
        dequeue(q);

    while (tmp.head != NULL)
        enqueue(q, dequeue(&tmp));
}

/* ============================================================
   10) Запись в файл / уничтожение / восстановление
   ============================================================ */
void save_to_file(Queue *q, const char *filename) {
    ofstream f(filename);
    if (!f) { cout << "Ошибка открытия файла для записи\n"; return; }
    QueueNode *p = q->head;
    while (p != NULL) { f << p->key << "\n"; p = p->next; }
    f.close();
}

void destroy_queue(Queue *&q) {
    while (q->head != NULL) dequeue(q);
    delete q;
    q = NULL;
}

void load_from_file(Queue *&q, const char *filename) {
    q = create_empty();
    ifstream f(filename);
    if (!f) { cout << "Ошибка открытия файла для чтения\n"; return; }
    int key;
    while (f >> key) enqueue(q, key);
    f.close();
}

/* ============================================================
   main — последовательное выполнение задач 1–12
   ============================================================ */
int main() {
    setlocale(LC_ALL, ".65001");

    Queue *q = create_empty();
    int n, key, pos, target, k, start;

    /* ---------- Ввод исходной очереди ---------- */
    cout << "Введите количество элементов исходной очереди: ";
    cin >> n;
    create_queue(q, n);
    cout << "Исходная очередь: ";
    print_queue(q);

    /* ---------- 1) Добавить в начало ---------- */
    cout << "\n1) Добавить элемент в начало (в голову). Введите ключ: ";
    cin >> key;
    add_front(q, key);
    cout << "После добавления в начало: ";
    print_queue(q);

    /* ---------- 2) Добавить в конец ---------- */
    cout << "\n2) Добавить элемент в конец (в хвост). Введите ключ: ";
    cin >> key;
    add_back(q, key);
    cout << "После добавления в конец: ";
    print_queue(q);

    /* ---------- 3) Добавить по индексу ---------- */
    cout << "\n3) Добавить элемент по индексу. Введите индекс и ключ: ";
    cin >> pos >> key;
    insert_at(q, pos, key);
    cout << "После добавления по индексу: ";
    print_queue(q);

    /* ---------- 4) Добавить перед каждым элементом со значением target ---------- */
    cout << "\n4) Добавить элемент перед каждым элементом со значением. "
            "Введите target и ключ: ";
    cin >> target >> key;
    insert_before_value(q, target, key);
    cout << "После добавления перед: ";
    print_queue(q);

    /* ---------- 5) Добавить после каждого элемента со значением target ---------- */
    cout << "\n5) Добавить элемент после каждого элемента со значением. "
            "Введите target и ключ: ";
    cin >> target >> key;
    insert_after_value(q, target, key);
    cout << "После добавления после: ";
    print_queue(q);

    /* ---------- 6) Удалить k элементов с индекса ---------- */
    cout << "\n6) Удалить k элементов начиная с индекса. Введите индекс и k: ";
    cin >> start >> k;
    remove_k_from_index(q, start, k);
    cout << "После удаления: ";
    print_queue(q);

    /* ---------- 7) Добавить k элементов с индекса ---------- */
    cout << "\n7) Добавить k элементов начиная с индекса. Введите индекс и k: ";
    cin >> start >> k;
    add_k_from_index(q, start, k);
    cout << "После добавления k элементов: ";
    print_queue(q);

    /* ---------- 8) Сортировка вставками (пошаговый вывод) ---------- */
    cout << "\n8) Сортировка методом вставки (пошаговый вывод):\n";
    sort_insertion(q);
    cout << "Отсортированная очередь: ";
    print_queue(q);

    /* ---------- 9) Удалить k элементов из конца ---------- */
    cout << "\n9) Удалить k элементов из конца (с хвоста). Введите k: ";
    cin >> k;
    delete_from_end(q, k);
    cout << "После удаления из конца: ";
    print_queue(q);

    /* ---------- 10) Запись в файл, уничтожение, печать ---------- */
    save_to_file(q, "queue.txt");
    cout << "\n10) Очередь записана в queue.txt\n";
    destroy_queue(q);
    cout << "После уничтожения: ";
    if (q == NULL) cout << "Очередь пустая\n";
    else print_queue(q);

    /* ---------- 11) Восстановление из файла ---------- */
    load_from_file(q, "queue.txt");
    cout << "\n11) После восстановления из файла: ";
    print_queue(q);

    /* ---------- 12) Уничтожение ---------- */
    destroy_queue(q);
    cout << "\n12) Очередь уничтожена.\n";

    return 0;
}