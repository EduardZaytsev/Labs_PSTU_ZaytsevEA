#include <iostream>
#include <fstream>
using namespace std;

/* ============================================================
   СТЕК на основе однонаправленного списка (LIFO)
   ============================================================ */
struct StackNode {
    int key;
    StackNode *next;
};

struct Stack {
    StackNode *top;   // вершина стека
    int size;         // количество элементов
};

/* Создание пустого стека */
Stack* create_empty() {
    Stack *s = new Stack;
    s->top = NULL;
    s->size = 0;
    return s;
}

/* Печать стека. Если пуст — "Стек пустой" */
void print_stack(Stack *s) {
    if (s->top == NULL) { cout << "Стек пустой\n"; return; }
    StackNode *p = s->top;
    cout << "(вершина) ";
    while (p != NULL) { cout << p->key << " "; p = p->next; }
    cout << "(основание)\n";
}

/* push — добавить в вершину */
void push(Stack *s, int key) {
    StackNode *p = new StackNode;
    p->key = key;
    p->next = s->top;
    s->top = p;
    s->size++;
}

/* pop — удалить вершину, вернуть ключ (или -1, если пусто) */
int pop(Stack *s) {
    if (s->top == NULL) return -1;
    StackNode *p = s->top;
    int key = p->key;
    s->top = p->next;
    delete p;
    s->size--;
    return key;
}

/* Создание стека из n элементов, ввод с клавиатуры.
   Ключи вводятся так, чтобы вершина = первый введённый.
   Для этого пушим в обратном порядке: сначала последний, потом ... первый. */
void create_stack(Stack *s, int n) {
    int *arr = new int[n];
    for (int i = 0; i < n; i++) {
        cout << "  Элемент " << (i + 1) << ": ";
        cin >> arr[i];
    }
    for (int i = n - 1; i >= 0; i--)
        push(s, arr[i]);
    delete[] arr;
}

/* ============================================================
   1) Добавить элемент в начало (в вершину)
   ============================================================ */
void add_front(Stack *s, int key) {
    push(s, key);
}

/* ============================================================
   2) Добавить элемент в конец (в основание)
   Для стека «конец» — это основание. Чтобы добавить в основание,
   перекладываем все элементы в tmp, пушим новый, возвращаем tmp.
   ============================================================ */
void add_back(Stack *s, int key) {
    Stack tmp;
    tmp.top = NULL; tmp.size = 0;
    while (s->top != NULL)
        push(&tmp, pop(s));
    push(s, key);
    while (tmp.top != NULL)
        push(s, pop(&tmp));
}

/* ============================================================
   3) Добавить элемент по заданному индексу (0 — в вершину)
   ============================================================ */
void insert_at(Stack *s, int pos, int key) {
    if (pos <= 0) { push(s, key); return; }

    Stack tmp;
    tmp.top = NULL; tmp.size = 0;

    int i = 0;
    while (i < pos && s->top != NULL) {
        push(&tmp, pop(s));
        i++;
    }
    push(s, key);
    while (tmp.top != NULL)
        push(s, pop(&tmp));
}

/* ============================================================
   4) Добавить элемент ПЕРЕД КАЖДЫМ элементом со значением target
   ============================================================ */
void insert_before_value(Stack *s, int target, int key) {
    Stack tmp;
    tmp.top = NULL; tmp.size = 0;

    while (s->top != NULL) {
        int v = pop(s);
        if (v == target)
            push(&tmp, key);   /* key окажется перед target (выше в стеке) */
        push(&tmp, v);
    }
    while (tmp.top != NULL)
        push(s, pop(&tmp));
}

/* ============================================================
   5) Добавить элемент ПОСЛЕ КАЖДОГО элемента со значением target
   ============================================================ */
void insert_after_value(Stack *s, int target, int key) {
    Stack tmp;
    tmp.top = NULL; tmp.size = 0;

    while (s->top != NULL) {
        int v = pop(s);
        push(&tmp, v);
        if (v == target)
            push(&tmp, key);   /* key окажется после target (ниже в стеке) */
    }
    while (tmp.top != NULL)
        push(s, pop(&tmp));
}

/* ============================================================
   6) Удалить k элементов начиная с заданного индекса (включая этот)
   ============================================================ */
void remove_k_from_index(Stack *s, int start, int k) {
    if (k <= 0 || s->top == NULL) return;

    Stack tmp;
    tmp.top = NULL; tmp.size = 0;

    int i = 0;
    while (i < start && s->top != NULL) {
        push(&tmp, pop(s));
        i++;
    }
    for (int j = 0; j < k && s->top != NULL; j++)
        pop(s);

    while (tmp.top != NULL)
        push(s, pop(&tmp));
}

/* ============================================================
   7) Добавить k элементов начиная с заданного индекса (включая этот)
   ============================================================ */
void add_k_from_index(Stack *s, int start, int k) {
    for (int j = 0; j < k; j++) {
        int key;
        cout << "  Введите ключ " << (j + 1) << "-го из " << k << ": ";
        cin >> key;
        insert_at(s, start + j, key);
    }
}

/* ============================================================
   8) Сортировка методом вставки (пошаговый вывод)
   Стек не даёт произвольного доступа, поэтому извлекаем в массив,
   сортируем вставками, заливаем обратно (с конца, чтобы вершина
   восстановилась).
   ============================================================ */
void sort_insertion(Stack *s) {
    if (s->size <= 1) return;

    int n = s->size;
    int *arr = new int[n];

    /* Извлекаем из стека — arr[0] = вершина */
    for (int i = 0; i < n; i++)
        arr[i] = pop(s);

    /* Сортировка вставками (по возрастанию, от вершины к основанию) */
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

    /* Заливаем обратно: пушим с конца массива, чтобы arr[0] стал вершиной */
    for (int i = n - 1; i >= 0; i--)
        push(s, arr[i]);

    delete[] arr;
}

/* ============================================================
   9) Удалить k элементов из конца (с основания)
   В стеке удаление только с вершины, поэтому перекладываем
   keep = size - k элементов в tmp, удаляем k из s, возвращаем tmp.
   ============================================================ */
void delete_from_end(Stack *s, int k) {
    if (k <= 0 || s->top == NULL) return;
    if (k > s->size) k = s->size;

    int keep = s->size - k;
    Stack tmp;
    tmp.top = NULL; tmp.size = 0;

    /* Перекладываем keep элементов (с вершины) в tmp */
    for (int i = 0; i < keep; i++)
        push(&tmp, pop(s));

    /* Оставшиеся k элементов в s — удаляем */
    while (s->top != NULL)
        pop(s);

    /* Возвращаем keep обратно */
    while (tmp.top != NULL)
        push(s, pop(&tmp));
}

/* ============================================================
   10) Запись в файл / уничтожение / восстановление
   ============================================================ */
void save_to_file(Stack *s, const char *filename) {
    ofstream f(filename);
    if (!f) { cout << "Ошибка открытия файла для записи\n"; return; }
    StackNode *p = s->top;
    while (p != NULL) { f << p->key << "\n"; p = p->next; }
    f.close();
}

void destroy_stack(Stack *&s) {
    while (s->top != NULL) pop(s);
    delete s;
    s = NULL;
}

void load_from_file(Stack *&s, const char *filename) {
    s = create_empty();
    ifstream f(filename);
    if (!f) { cout << "Ошибка открытия файла для чтения\n"; return; }

    int keys[1024], n = 0;
    int key;
    while (f >> key) {
        if (n < 1024) keys[n++] = key;
    }
    f.close();

    /* Пушим с конца массива, чтобы первый прочитанный оказался в вершине */
    for (int i = n - 1; i >= 0; i--)
        push(s, keys[i]);
}

/* ============================================================
   main — последовательное выполнение задач 1–12
   ============================================================ */
int main() {
    setlocale(LC_ALL, ".65001");

    Stack *s = create_empty();
    int n, key, pos, target, k, start;

    /* ---------- Ввод исходного стека ---------- */
    cout << "Введите количество элементов исходного стека: ";
    cin >> n;
    create_stack(s, n);
    cout << "Исходный стек: ";
    print_stack(s);

    /* ---------- 1) Добавить в начало ---------- */
    cout << "\n1) Добавить элемент в начало (в вершину). Введите ключ: ";
    cin >> key;
    add_front(s, key);
    cout << "После добавления в начало: ";
    print_stack(s);

    /* ---------- 2) Добавить в конец ---------- */
    cout << "\n2) Добавить элемент в конец (в основание). Введите ключ: ";
    cin >> key;
    add_back(s, key);
    cout << "После добавления в конец: ";
    print_stack(s);

    /* ---------- 3) Добавить по индексу ---------- */
    cout << "\n3) Добавить элемент по индексу. Введите индекс и ключ: ";
    cin >> pos >> key;
    insert_at(s, pos, key);
    cout << "После добавления по индексу: ";
    print_stack(s);

    /* ---------- 4) Добавить перед каждым элементом со значением target ---------- */
    cout << "\n4) Добавить элемент перед каждым элементом со значением. "
            "Введите target и ключ: ";
    cin >> target >> key;
    insert_before_value(s, target, key);
    cout << "После добавления перед: ";
    print_stack(s);

    /* ---------- 5) Добавить после каждого элемента со значением target ---------- */
    cout << "\n5) Добавить элемент после каждого элемента со значением. "
            "Введите target и ключ: ";
    cin >> target >> key;
    insert_after_value(s, target, key);
    cout << "После добавления после: ";
    print_stack(s);

    /* ---------- 6) Удалить k элементов с индекса ---------- */
    cout << "\n6) Удалить k элементов начиная с индекса. Введите индекс и k: ";
    cin >> start >> k;
    remove_k_from_index(s, start, k);
    cout << "После удаления: ";
    print_stack(s);

    /* ---------- 7) Добавить k элементов с индекса ---------- */
    cout << "\n7) Добавить k элементов начиная с индекса. Введите индекс и k: ";
    cin >> start >> k;
    add_k_from_index(s, start, k);
    cout << "После добавления k элементов: ";
    print_stack(s);

    /* ---------- 8) Сортировка вставками (пошаговый вывод) ---------- */
    cout << "\n8) Сортировка методом вставки (пошаговый вывод):\n";
    sort_insertion(s);
    cout << "Отсортированный стек: ";
    print_stack(s);

    /* ---------- 9) Удалить k элементов из конца ---------- */
    cout << "\n9) Удалить k элементов из конца (с основания). Введите k: ";
    cin >> k;
    delete_from_end(s, k);
    cout << "После удаления из конца: ";
    print_stack(s);

    /* ---------- 10) Запись в файл, уничтожение, печать ---------- */
    save_to_file(s, "stack.txt");
    cout << "\n10) Стек записан в stack.txt\n";
    destroy_stack(s);
    cout << "После уничтожения: ";
    if (s == NULL) cout << "Стек пустой\n";
    else print_stack(s);

    /* ---------- 11) Восстановление из файла ---------- */
    load_from_file(s, "stack.txt");
    cout << "\n11) После восстановления из файла: ";
    print_stack(s);

    /* ---------- 12) Уничтожение ---------- */
    destroy_stack(s);
    cout << "\n12) Стек уничтожен.\n";

    return 0;
}