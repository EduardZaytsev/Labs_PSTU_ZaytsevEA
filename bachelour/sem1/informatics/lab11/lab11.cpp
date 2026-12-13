#include <iostream>
#include <fstream>
using namespace std;

/* ==================== Структура ==================== */
struct Node {
    int key;
    Node *prev;
    Node *next;
};

/* ==================== 1. Создание пустого списка ==================== */
Node* create_empty() {
    return NULL;
}

/* ==================== Добавление в конец (вспомогательная) ==================== */
void append(Node *&head, Node *&tail, int key) {
    Node *p = new Node;
    p->key = key;
    p->next = NULL;
    p->prev = tail;
    if (tail) tail->next = p;
    else      head = p;
    tail = p;
}

/* ==================== Создание списка из n элементов ==================== */
void create_list(Node *&head, Node *&tail, int n) {
    head = tail = NULL;
    for (int i = 1; i <= n; i++)
        append(head, tail, i * 10);   /* ключи 10, 20, 30, ... */
}

/* ==================== 2. Печать ==================== */
void print_list(Node *head) {
    if (head == NULL) {
        cout << "Список пустой\n";
        return;
    }
    Node *p = head;
    while (p != NULL) {
        cout << p->key << " ";
        p = p->next;
    }
    cout << "\n";
}

/* ==================== 3. Добавление элемента с заданным номером ====================
   Номер понимается как позиция вставки (0 — перед первым, 1 — после первого и т.д.).
   Если номер >= длины списка — элемент добавляется в конец. */
void insert_at(Node *&head, Node *&tail, int pos, int key) {
    Node *p = new Node;
    p->key = key;
    p->prev = p->next = NULL;

    /* вставка в начало */
    if (pos <= 0 || head == NULL) {
        p->next = head;
        if (head) head->prev = p;
        else      tail = p;
        head = p;
        return;
    }

    /* идём до элемента с индексом pos-1 */
    Node *cur = head;
    int i = 0;
    while (cur->next != NULL && i < pos - 1) {
        cur = cur->next;
        i++;
    }

    /* вставка после cur */
    p->prev = cur;
    p->next = cur->next;
    if (cur->next) cur->next->prev = p;
    else           tail = p;
    cur->next = p;
}

/* ==================== 4. Удаление K элементов из конца ==================== */
void delete_from_end(Node *&head, Node *&tail, int k) {
    for (int i = 0; i < k && tail != NULL; i++) {
        Node *p = tail;
        tail = tail->prev;
        if (tail) tail->next = NULL;
        else      head = NULL;
        delete p;
    }
}

/* ==================== 5. Запись в файл ==================== */
void save_to_file(Node *head, const char *filename) {
    ofstream f(filename);
    if (!f) {
        cout << "Ошибка открытия файла для записи\n";
        return;
    }
    Node *p = head;
    while (p != NULL) {
        f << p->key << "\n";
        p = p->next;
    }
    f.close();
}

/* ==================== 6. Уничтожение списка ==================== */
void destroy_list(Node *&head, Node *&tail) {
    Node *p = head;
    while (p != NULL) {
        Node *next = p->next;
        delete p;
        p = next;
    }
    head = tail = NULL;
}

/* ==================== 7. Восстановление из файла ==================== */
void load_from_file(Node *&head, Node *&tail, const char *filename) {
    head = tail = NULL;
    ifstream f(filename);
    if (!f) {
        cout << "Ошибка открытия файла для чтения\n";
        return;
    }
    int key;
    while (f >> key)
        append(head, tail, key);
    f.close();
}

/* ==================== main ==================== */
int main() {
    Node *head = NULL, *tail = NULL;
    int n, pos, key, k;

    cout << "Введите количество элементов списка: ";
    cin >> n;
    create_list(head, tail, n);
    cout << "Исходный список: ";
    print_list(head);

    cout << "\nВведите номер (позицию) для добавления: ";
    cin >> pos;
    cout << "Введите ключ нового элемента: ";
    cin >> key;
    insert_at(head, tail, pos, key);
    cout << "Список после добавления: ";
    print_list(head);

    cout << "\nВведите K (сколько элементов удалить из конца): ";
    cin >> k;
    delete_from_end(head, tail, k);
    cout << "Список после удаления: ";
    print_list(head);

    /* --- запись в файл --- */
    save_to_file(head, "list.txt");
    cout << "\nСписок записан в list.txt\n";

    /* --- уничтожение и проверка --- */
    destroy_list(head, tail);
    cout << "После уничтожения: ";
    print_list(head);

    /* --- восстановление из файла --- */
    load_from_file(head, tail, "list.txt");
    cout << "После восстановления: ";
    print_list(head);

    /* --- финальное уничтожение --- */
    destroy_list(head, tail);

    return 0;
}