#include <iostream>
#include <fstream>
using namespace std;

/* ============================================================
   ОДНОНАПРАВЛЕННЫЙ СПИСОК
   ============================================================ */
struct Node1 {
    int key;
    Node1 *next;
};

/* 1. Создание пустого списка */
Node1* create_empty1() { return NULL; }

/* Добавление в конец (вспомогательная) */
void append1(Node1 *&head, int key) {
    Node1 *p = new Node1;
    p->key = key;
    p->next = NULL;
    if (head == NULL) { head = p; return; }
    Node1 *cur = head;
    while (cur->next != NULL) cur = cur->next;
    cur->next = p;
}

/* Создание списка из n элементов (ключи 10,20,30...) */
void create_list1(Node1 *&head, int n) {
    head = NULL;
    for (int i = 1; i <= n; i++)
        append1(head, i * 10);
}

/* 4. Печать списка */
void print_list1(Node1 *head) {
    if (head == NULL) { cout << "Список пустой\n"; return; }
    Node1 *p = head;
    while (p != NULL) { cout << p->key << " "; p = p->next; }
    cout << "\n";
}

/* 2. Добавление элемента с заданным номером (позиция вставки, 0 — в начало) */
void insert_at1(Node1 *&head, int pos, int key) {
    Node1 *p = new Node1;
    p->key = key;
    p->next = NULL;

    if (pos <= 0 || head == NULL) {
        p->next = head;
        head = p;
        return;
    }
    Node1 *cur = head;
    int i = 0;
    while (cur->next != NULL && i < pos - 1) { cur = cur->next; i++; }
    p->next = cur->next;
    cur->next = p;
}

/* 3. Удаление K элементов из конца (для однонаправленного — с проходом) */
void delete_from_end1(Node1 *&head, int k) {
    for (int i = 0; i < k && head != NULL; i++) {
        if (head->next == NULL) { delete head; head = NULL; break; }
        Node1 *cur = head;
        while (cur->next->next != NULL) cur = cur->next;
        delete cur->next;
        cur->next = NULL;
    }
}

/* 5. Запись в файл */
void save_to_file1(Node1 *head, const char *filename) {
    ofstream f(filename);
    if (!f) { cout << "Ошибка открытия файла для записи\n"; return; }
    Node1 *p = head;
    while (p != NULL) { f << p->key << "\n"; p = p->next; }
    f.close();
}

/* 6. Уничтожение списка */
void destroy_list1(Node1 *&head) {
    Node1 *p = head;
    while (p != NULL) {
        Node1 *next = p->next;
        delete p;
        p = next;
    }
    head = NULL;
}

/* 7. Восстановление из файла */
void load_from_file1(Node1 *&head, const char *filename) {
    head = NULL;
    ifstream f(filename);
    if (!f) { cout << "Ошибка открытия файла для чтения\n"; return; }
    int key;
    while (f >> key) append1(head, key);
    f.close();
}

/* ============================================================
   ДВУНАПРАВЛЕННЫЙ СПИСОК
   ============================================================ */
struct Node2 {
    int key;
    Node2 *prev;
    Node2 *next;
};

Node2* create_empty2() { return NULL; }

void append2(Node2 *&head, Node2 *&tail, int key) {
    Node2 *p = new Node2;
    p->key = key;
    p->next = NULL;
    p->prev = tail;
    if (tail) tail->next = p;
    else      head = p;
    tail = p;
}

void create_list2(Node2 *&head, Node2 *&tail, int n) {
    head = tail = NULL;
    for (int i = 1; i <= n; i++)
        append2(head, tail, i * 10);
}

void print_list2(Node2 *head) {
    if (head == NULL) { cout << "Список пустой\n"; return; }
    Node2 *p = head;
    while (p != NULL) { cout << p->key << " "; p = p->next; }
    cout << "\n";
}

/* 2. Добавление элемента с заданным номером (позиция вставки) */
void insert_at2(Node2 *&head, Node2 *&tail, int pos, int key) {
    Node2 *p = new Node2;
    p->key = key;
    p->prev = p->next = NULL;

    if (pos <= 0 || head == NULL) {
        p->next = head;
        if (head) head->prev = p;
        else      tail = p;
        head = p;
        return;
    }
    Node2 *cur = head;
    int i = 0;
    while (cur->next != NULL && i < pos - 1) { cur = cur->next; i++; }
    p->prev = cur;
    p->next = cur->next;
    if (cur->next) cur->next->prev = p;
    else           tail = p;
    cur->next = p;
}

/* 3. Удаление K элементов из конца (O(1) на элемент благодаря tail) */
void delete_from_end2(Node2 *&head, Node2 *&tail, int k) {
    for (int i = 0; i < k && tail != NULL; i++) {
        Node2 *p = tail;
        tail = tail->prev;
        if (tail) tail->next = NULL;
        else      head = NULL;
        delete p;
    }
}

void save_to_file2(Node2 *head, const char *filename) {
    ofstream f(filename);
    if (!f) { cout << "Ошибка открытия файла для записи\n"; return; }
    Node2 *p = head;
    while (p != NULL) { f << p->key << "\n"; p = p->next; }
    f.close();
}

void destroy_list2(Node2 *&head, Node2 *&tail) {
    Node2 *p = head;
    while (p != NULL) {
        Node2 *next = p->next;
        delete p;
        p = next;
    }
    head = tail = NULL;
}

void load_from_file2(Node2 *&head, Node2 *&tail, const char *filename) {
    head = tail = NULL;
    ifstream f(filename);
    if (!f) { cout << "Ошибка открытия файла для чтения\n"; return; }
    int key;
    while (f >> key) append2(head, tail, key);
    f.close();
}

/* ============================================================
   main — полный порядок выполнения работы (пункты 1–10)
   ============================================================ */
int main() {
    setlocale(LC_ALL, ".65001");

    /* ============ ОДНОНАПРАВЛЕННЫЙ СПИСОК ============ */
    cout << "########## ОДНОНАПРАВЛЕННЫЙ СПИСОК ##########\n";

    Node1 *head1 = NULL;
    int n1, pos1, key1, k1;

    /* 1. Создание списка */
    cout << "\n1. Введите количество элементов: ";
    cin >> n1;
    create_list1(head1, n1);
    cout << "Создан список: ";
    print_list1(head1);

    /* 3-4. Добавление элемента с заданным номером + печать */
    cout << "\n2. Введите номер для добавления: ";
    cin >> pos1;
    cout << "Введите ключ: ";
    cin >> key1;
    insert_at1(head1, pos1, key1);
    cout << "После добавления: ";
    print_list1(head1);

    /* 3-4. Удаление K из конца + печать */
    cout << "\n3. Введите K (удалить из конца): ";
    cin >> k1;
    delete_from_end1(head1, k1);
    cout << "После удаления: ";
    print_list1(head1);

    /* 5. Запись в файл */
    save_to_file1(head1, "list1.txt");
    cout << "\n4. Список записан в list1.txt\n";

    /* 6-7. Уничтожение и печать (должно быть "Список пустой") */
    destroy_list1(head1);
    cout << "5. После уничтожения: ";
    print_list1(head1);

    /* 8-9. Восстановление и печать */
    load_from_file1(head1, "list1.txt");
    cout << "6. После восстановления: ";
    print_list1(head1);

    /* 10. Уничтожение */
    destroy_list1(head1);

    /* ============ ДВУНАПРАВЛЕННЫЙ СПИСОК (вариант 10) ============ */
    cout << "\n########## ДВУНАПРАВЛЕННЫЙ СПИСОК (ВАРИАНТ 10) ##########\n";

    Node2 *head2 = NULL, *tail2 = NULL;
    int n2, pos2, key2, k2;

    cout << "\n1. Введите количество элементов: ";
    cin >> n2;
    create_list2(head2, tail2, n2);
    cout << "Создан список: ";
    print_list2(head2);

    cout << "\n2. Введите номер (позицию) для добавления: ";
    cin >> pos2;
    cout << "Введите ключ нового элемента: ";
    cin >> key2;
    insert_at2(head2, tail2, pos2, key2);
    cout << "После добавления: ";
    print_list2(head2);

    cout << "\n3. Введите K (сколько удалить из конца): ";
    cin >> k2;
    delete_from_end2(head2, tail2, k2);
    cout << "После удаления: ";
    print_list2(head2);

    save_to_file2(head2, "list2.txt");
    cout << "\n4. Список записан в list2.txt\n";

    destroy_list2(head2, tail2);
    cout << "5. После уничтожения: ";
    print_list2(head2);

    load_from_file2(head2, tail2, "list2.txt");
    cout << "6. После восстановления: ";
    print_list2(head2);

    destroy_list2(head2, tail2);

    return 0;
}