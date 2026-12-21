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

/* 1. Создание пустой очереди */
Queue* create_queue() {
    Queue *q = new Queue;
    q->head = q->tail = NULL;
    q->size = 0;
    return q;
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

/* 4. Печать очереди (от головы к хвосту) */
void print_queue(Queue *q) {
    if (q->head == NULL) { cout << "Очередь пустая\n"; return; }
    QueueNode *p = q->head;
    cout << "(голова) ";
    while (p != NULL) { cout << p->key << " "; p = p->next; }
    cout << "(хвост)\n";
}

/* Создание очереди из n элементов: ключи 10,20,... */
void create_queue(Queue *q, int n) {
    for (int i = 1; i <= n; i++)
        enqueue(q, i * 10);
}

/* 2. Добавление элемента с заданным номером.
   Номер — позиция от головы (0 — перед головой, 1 — после первого и т.д.).
   Реализация: перекладываем элементы во вспомогательную очередь до позиции,
   вставляем новый, возвращаем обратно. */
void insert_at(Queue *q, int pos, int key) {
    if (pos <= 0) {
        QueueNode *p = new QueueNode;
        p->key = key;
        p->next = q->head;
        q->head = p;
        if (q->tail == NULL) q->tail = p;
        q->size++;
        return;
    }

    Queue left, right;
    left.head = left.tail = NULL; left.size = 0;
    right.head = right.tail = NULL; right.size = 0;

    /* left = первые pos элементов */
    int i = 0;
    while (i < pos && q->head != NULL) {
        enqueue(&left, dequeue(q));
        i++;
    }
    /* right = оставшиеся элементы q */
    while (q->head != NULL)
        enqueue(&right, dequeue(q));

    /* Собираем: left → key → right */
    while (left.head != NULL)  enqueue(q, dequeue(&left));
    enqueue(q, key);
    while (right.head != NULL) enqueue(q, dequeue(&right));
}

/* 3. Удаление K элементов из конца (с хвоста).
   В классической очереди удаление с хвоста не предусмотрено, поэтому
   перекладываем все элементы во вспомогательную очередь, кроме последних K,
   затем возвращаем оставшиеся обратно. */
void delete_from_tail(Queue *q, int k) {
    if (k <= 0 || q->head == NULL) return;
    if (k > q->size) k = q->size;

    int keep = q->size - k;
    Queue tmp;
    tmp.head = tmp.tail = NULL;
    tmp.size = 0;

    /* Перекладываем keep элементов во временную очередь */
    for (int i = 0; i < keep; i++)
        enqueue(&tmp, dequeue(q));

    /* Оставшиеся k элементов в q — удаляем */
    while (q->head != NULL)
        dequeue(q);

    /* Возвращаем keep элементов обратно */
    while (tmp.head != NULL)
        enqueue(q, dequeue(&tmp));
}

/* 5. Запись очереди в файл (от головы к хвосту) */
void save_to_file(Queue *q, const char *filename) {
    ofstream f(filename);
    if (!f) { cout << "Ошибка открытия файла для записи\n"; return; }
    QueueNode *p = q->head;
    while (p != NULL) { f << p->key << "\n"; p = p->next; }
    f.close();
}

/* 6. Уничтожение очереди */
void destroy_queue(Queue *&q) {
    while (q->head != NULL) dequeue(q);
    delete q;
    q = NULL;
}

/* 7. Восстановление очереди из файла.
   Файл хранит ключи от головы к хвосту. Читаем и enqueue по порядку —
   очередь восстановится в исходном порядке. */
void load_from_file(Queue *&q, const char *filename) {
    q = create_queue();
    ifstream f(filename);
    if (!f) { cout << "Ошибка открытия файла для чтения\n"; return; }
    int key;
    while (f >> key)
        enqueue(q, key);
    f.close();
}

/* ============================================================
   main — полный порядок выполнения работы (пункты 1–10)
   ============================================================ */
int main() {
    setlocale(LC_ALL, ".65001");
    Queue *q = create_queue();
    int n, pos, key, k;
    /* 1. Создание очереди */
    cout << "1. Введите количество элементов: ";
    cin >> n;
    create_queue(q, n);
    cout << "Создана очередь: ";
    print_queue(q);

    /* 2-4. Добавление элемента с заданным номером + печать */
    cout << "\n2. Введите номер (позицию от головы) для добавления: ";
    cin >> pos;
    cout << "Введите ключ нового элемента: ";
    cin >> key;
    insert_at(q, pos, key);
    cout << "После добавления: ";
    print_queue(q);

    /* 3-4. Удаление K элементов из конца (с хвоста) + печать */
    cout << "\n3. Введите K (сколько удалить с хвоста): ";
    cin >> k;
    delete_from_tail(q, k);
    cout << "После удаления: ";
    print_queue(q);

    /* 5. Запись в файл */
    save_to_file(q, "queue.txt");
    cout << "\n4. Очередь записана в queue.txt\n";

    /* 6-7. Уничтожение и печать (должно быть "Очередь пустая") */
    destroy_queue(q);
    cout << "5. После уничтожения: ";
    if (q == NULL) cout << "Очередь пустая\n";
    else print_queue(q);

    /* 8-9. Восстановление и печать */
    load_from_file(q, "queue.txt");
    cout << "6. После восстановления: ";
    print_queue(q);

    /* 10. Уничтожение */
    destroy_queue(q);

    return 0;
}