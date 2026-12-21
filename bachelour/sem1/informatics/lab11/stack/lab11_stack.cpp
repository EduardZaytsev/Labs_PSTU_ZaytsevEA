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

/* 1. Создание пустого стека */
Stack* create_stack() {
    Stack *s = new Stack;
    s->top = NULL;
    s->size = 0;
    return s;
}

/* push — добавить в вершину (в начало списка) */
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

/* 4. Печать стека (от вершины к основанию) */
void print_stack(Stack *s) {
    if (s->top == NULL) { cout << "Стек пустой\n"; return; }
    StackNode *p = s->top;
    cout << "(вершина) ";
    while (p != NULL) { cout << p->key << " "; p = p->next; }
    cout << "(основание)\n";
}

/* Создание стека из n элементов: ключи 10,20,... добавляются так,
   чтобы в вершине оказался первый (10). Для наглядности:
   push n раз ключи n*10, (n-1)*10, ..., 10 — тогда вершина = 10. */
void create_stack(Stack *s, int n) {
    for (int i = n; i >= 1; i--)
        push(s, i * 10);
}

/* 2. Добавление элемента с заданным номером.
   Номер — позиция от вершины (0 — вершина, 1 — следующий и т.д.).
   Реализация: перекладываем элементы во вспомогательный стек до позиции,
   вставляем новый, возвращаем обратно. */
void insert_at(Stack *s, int pos, int key) {
    if (pos <= 0) { push(s, key); return; }

    Stack tmp;
    tmp.top = NULL;
    tmp.size = 0;

    int i = 0;
    while (i < pos && s->top != NULL) {
        push(&tmp, pop(s));
        i++;
    }
    push(s, key);
    while (tmp.top != NULL)
        push(s, pop(&tmp));
}

/* 3. Удаление K элементов из конца (с вершины) */
void delete_from_top(Stack *s, int k) {
    for (int i = 0; i < k && s->top != NULL; i++)
        pop(s);
}

/* 5. Запись стека в файл (от вершины к основанию) */
void save_to_file(Stack *s, const char *filename) {
    ofstream f(filename);
    if (!f) { cout << "Ошибка открытия файла для записи\n"; return; }
    StackNode *p = s->top;
    while (p != NULL) { f << p->key << "\n"; p = p->next; }
    f.close();
}

/* 6. Уничтожение стека */
void destroy_stack(Stack *&s) {
    while (s->top != NULL) pop(s);
    delete s;
    s = NULL;
}

/* 7. Восстановление стека из файла.
   Файл хранит ключи от вершины к основанию (как save_to_file).
   Читаем и пушим в обратном порядке, чтобы вершина восстановилась. */
void load_from_file(Stack *&s, const char *filename) {
    s = create_stack();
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
   main — полный порядок выполнения работы (пункты 1–10)
   ============================================================ */
int main() {
    setlocale(LC_ALL, ".65001");
    Stack *s = create_stack();
    int n, pos, key, k;

    /* 1. Создание стека */
    cout << "1. Введите количество элементов: ";
    cin >> n;
    create_stack(s, n);
    cout << "Создан стек: ";
    print_stack(s);

    /* 2-4. Добавление элемента с заданным номером + печать */
    cout << "\n2. Введите номер (позицию от вершины) для добавления: ";
    cin >> pos;
    cout << "Введите ключ нового элемента: ";
    cin >> key;
    insert_at(s, pos, key);
    cout << "После добавления: ";
    print_stack(s);

    /* 3-4. Удаление K элементов из конца (с вершины) + печать */
    cout << "\n3. Введите K (сколько удалить с вершины): ";
    cin >> k;
    delete_from_top(s, k);
    cout << "После удаления: ";
    print_stack(s);

    /* 5. Запись в файл */
    save_to_file(s, "stack.txt");
    cout << "\n4. Стек записан в stack.txt\n";

    /* 6-7. Уничтожение и печать (должно быть "Стек пустой") */
    destroy_stack(s);
    cout << "5. После уничтожения: ";
    if (s == NULL) cout << "Стек пустой\n";
    else print_stack(s);

    /* 8-9. Восстановление и печать */
    load_from_file(s, "stack.txt");
    cout << "6. После восстановления: ";
    print_stack(s);

    /* 10. Уничтожение */
    destroy_stack(s);
    return 0;
}