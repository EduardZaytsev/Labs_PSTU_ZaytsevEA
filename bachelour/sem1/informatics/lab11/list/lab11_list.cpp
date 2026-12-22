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

Node1* create_empty1() { return NULL; }

void print_list1(Node1 *head) {
    if (head == NULL) { cout << "Список пустой\n"; return; }
    Node1 *p = head;
    while (p != NULL) { cout << p->key << " "; p = p->next; }
    cout << "\n";
}

void append1(Node1 *&head, int key) {
    Node1 *p = new Node1;
    p->key = key;
    p->next = NULL;
    if (head == NULL) { head = p; return; }
    Node1 *cur = head;
    while (cur->next != NULL) cur = cur->next;
    cur->next = p;
}

void create_list1(Node1 *&head, int n) {
    head = NULL;
    for (int i = 0; i < n; i++) {
        int key;
        cout << "  Элемент " << (i + 1) << ": ";
        cin >> key;
        append1(head, key);
    }
}

/* 1) Добавить в начало */
void prepend1(Node1 *&head, int key) {
    Node1 *p = new Node1;
    p->key = key;
    p->next = head;
    head = p;
}

/* 2) Добавить в конец */
void add_end1(Node1 *&head, int key) { append1(head, key); }

/* 3) Добавить по индексу */
void insert_at1(Node1 *&head, int pos, int key) {
    Node1 *p = new Node1;
    p->key = key;
    p->next = NULL;
    if (pos <= 0 || head == NULL) { p->next = head; head = p; return; }
    Node1 *cur = head;
    int i = 0;
    while (cur->next != NULL && i < pos - 1) { cur = cur->next; i++; }
    p->next = cur->next;
    cur->next = p;
}

/* 4) Добавить перед каждым элементом со значением target */
void insert_before_value1(Node1 *&head, int target, int key) {
    if (head == NULL) return;

    /* 1. Если head == target — вставляем один раз перед ним */
    if (head->key == target) {
        Node1 *p = new Node1;
        p->key = key;
        p->next = head;
        head = p;
        /* старый head теперь head->next — его уже обработали, начинаем с него */
        Node1 *cur = head->next;   /* старый head */
        while (cur != NULL && cur->next != NULL) {
            if (cur->next->key == target) {
                Node1 *p2 = new Node1;
                p2->key = key;
                p2->next = cur->next;
                cur->next = p2;
                cur = p2->next;
            } else {
                cur = cur->next;
            }
        }
        return;
    }

    /* 2. head != target — идём от head */
    Node1 *cur = head;
    while (cur != NULL && cur->next != NULL) {
        if (cur->next->key == target) {
            Node1 *p = new Node1;
            p->key = key;
            p->next = cur->next;
            cur->next = p;
            cur = p->next;
        } else {
            cur = cur->next;
        }
    }
}

/* 5) Добавить после каждого элемента со значением target */
void insert_after_value1(Node1 *&head, int target, int key) {
    Node1 *cur = head;
    while (cur != NULL) {
        if (cur->key == target) {
            Node1 *p = new Node1;
            p->key = key;
            p->next = cur->next;
            cur->next = p;
            cur = p->next;
        } else {
            cur = cur->next;
        }
    }
}

/* 6) Удалить k элементов с индекса (включая start) */
void remove_k_from_index1(Node1 *&head, int start, int k) {
    if (head == NULL || start < 0 || k <= 0) return;
    Node1 *prev = NULL, *cur = head;
    int i = 0;
    while (cur != NULL && i < start) { prev = cur; cur = cur->next; i++; }
    for (int j = 0; j < k && cur != NULL; j++) {
        Node1 *tmp = cur;
        cur = cur->next;
        delete tmp;
    }
    if (prev) prev->next = cur;
    else      head = cur;
}

/* 7) Добавить k элементов с индекса */
void add_k_from_index1(Node1 *&head, int start, int k) {
    for (int j = 0; j < k; j++) {
        int key;
        cout << "  Введите ключ " << (j + 1) << "-го из " << k << ": ";
        cin >> key;
        insert_at1(head, start + j, key);
    }
}

/* 8) Сортировка вставками (пошаговый вывод) */
void sort_insertion1(Node1 *&head) {
    if (head == NULL || head->next == NULL) return;

    Node1 *sorted = head;        // начало отсортированной части
    Node1 *cur = head->next;     // первый неотсортированный

    while (cur != NULL) {
        Node1 *next = cur->next;   // сохраняем следующий ДО перестановок
        int key = cur->key;

        /* Ищем место: первый узел отсортированной части, у которого key > cur->key */
        Node1 *pos = sorted;
        while (pos != cur && pos->key <= key)
            pos = pos->next;

        if (pos != cur) {
            /* 1. Отцепляем cur от текущего места.
               Нужен указатель на узел ПЕРЕД cur — но в однонаправленном
               его нет. Поэтому ищем prev от head до cur. */
            Node1 *prev = head;
            while (prev->next != cur) prev = prev->next;
            prev->next = cur->next;

            /* 2. Вставляем cur перед pos.
               Если pos == head — cur становится новым head. */
            if (pos == head) {
                cur->next = head;
                head = cur;
            } else {
                Node1 *prevPos = head;
                while (prevPos->next != pos) prevPos = prevPos->next;
                prevPos->next = cur;
                cur->next = pos;
            }

            /* 3. Обновляем sorted, если вставили перед началом */
            if (pos == sorted) sorted = cur;
        }

        cout << "  Шаг: ";
        print_list1(head);
        cur = next;
    }
}

/* 9) Удалить k элементов из конца */
void delete_from_end1(Node1 *&head, int k) {
    for (int i = 0; i < k && head != NULL; i++) {
        if (head->next == NULL) { delete head; head = NULL; break; }
        Node1 *cur = head;
        while (cur->next->next != NULL) cur = cur->next;
        delete cur->next;
        cur->next = NULL;
    }
}

/* 10) Файл / уничтожение */
void save_to_file1(Node1 *head, const char *filename) {
    ofstream f(filename);
    if (!f) { cout << "Ошибка открытия файла для записи\n"; return; }
    Node1 *p = head;
    while (p != NULL) { f << p->key << "\n"; p = p->next; }
    f.close();
}

void destroy_list1(Node1 *&head) {
    Node1 *p = head;
    while (p != NULL) { Node1 *next = p->next; delete p; p = next; }
    head = NULL;
}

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

void print_list2(Node2 *head) {
    if (head == NULL) { cout << "Список пустой\n"; return; }
    Node2 *p = head;
    while (p != NULL) { cout << p->key << " "; p = p->next; }
    cout << "\n";
}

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
    for (int i = 0; i < n; i++) {
        int key;
        cout << "  Элемент " << (i + 1) << ": ";
        cin >> key;
        append2(head, tail, key);
    }
}

/* 1) Добавить в начало */
void prepend2(Node2 *&head, Node2 *&tail, int key) {
    Node2 *p = new Node2;
    p->key = key;
    p->prev = NULL;
    p->next = head;
    if (head) head->prev = p;
    else      tail = p;
    head = p;
}

/* 2) Добавить в конец */
void add_end2(Node2 *&head, Node2 *&tail, int key) { append2(head, tail, key); }

/* 3) Добавить по индексу */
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

/* 4) Добавить перед каждым элементом со значением target */
void insert_before_value2(Node2 *&head, Node2 *&tail, int target, int key) {
    Node2 *cur = head;
    while (cur != NULL) {
        if (cur->key == target) {
            Node2 *p = new Node2;
            p->key = key;
            p->prev = cur->prev;
            p->next = cur;
            if (cur->prev) cur->prev->next = p;
            else           head = p;
            cur->prev = p;
            cur = cur->next;
        } else {
            cur = cur->next;
        }
    }
    if (tail == NULL && head != NULL) tail = head;
}

/* 5) Добавить после каждого элемента со значением target */
void insert_after_value2(Node2 *&head, Node2 *&tail, int target, int key) {
    Node2 *cur = head;
    while (cur != NULL) {
        if (cur->key == target) {
            Node2 *p = new Node2;
            p->key = key;
            p->prev = cur;
            p->next = cur->next;
            if (cur->next) cur->next->prev = p;
            else           tail = p;
            cur->next = p;
            cur = p->next;
        } else {
            cur = cur->next;
        }
    }
}

/* 6) Удалить k элементов с индекса */
void remove_k_from_index2(Node2 *&head, Node2 *&tail, int start, int k) {
    if (head == NULL || start < 0 || k <= 0) return;
    Node2 *cur = head;
    int i = 0;
    while (cur != NULL && i < start) { cur = cur->next; i++; }
    for (int j = 0; j < k && cur != NULL; j++) {
        Node2 *next = cur->next;
        if (cur->prev) cur->prev->next = next;
        else           head = next;
        if (next)      next->prev = cur->prev;
        else           tail = cur->prev;
        delete cur;
        cur = next;
    }
}

/* 7) Добавить k элементов с индекса */
void add_k_from_index2(Node2 *&head, Node2 *&tail, int start, int k) {
    for (int j = 0; j < k; j++) {
        int key;
        cout << "  Введите ключ " << (j + 1) << "-го из " << k << ": ";
        cin >> key;
        insert_at2(head, tail, start + j, key);
    }
}

/* 8) Сортировка вставками (перестановка узлов, пошаговый вывод) */
void sort_insertion2(Node2 *&head, Node2 *&tail) {
    if (!head || !head->next) return;

    Node2 *sorted = head;
    Node2 *cur = head->next;

    while (cur != NULL) {
        Node2 *next = cur->next;
        int key = cur->key;

        Node2 *pos = sorted;
        while (pos != cur && pos->key <= key)
            pos = pos->next;

        if (pos != cur) {
            if (cur->prev) cur->prev->next = cur->next;
            if (cur->next) cur->next->prev = cur->prev;
            if (cur == tail) tail = cur->prev;

            cur->prev = pos->prev;
            cur->next = pos;
            if (pos->prev) pos->prev->next = cur;
            else           head = cur;
            pos->prev = cur;

            if (pos == sorted) sorted = cur;
        }

        cout << "  Шаг: ";
        print_list2(head);
        cur = next;
    }
}

/* 9) Удалить k элементов из конца */
void delete_from_end2(Node2 *&head, Node2 *&tail, int k) {
    for (int i = 0; i < k && tail != NULL; i++) {
        Node2 *p = tail;
        tail = tail->prev;
        if (tail) tail->next = NULL;
        else      head = NULL;
        delete p;
    }
}

/* 10) Файл / уничтожение */
void save_to_file2(Node2 *head, const char *filename) {
    ofstream f(filename);
    if (!f) { cout << "Ошибка открытия файла для записи\n"; return; }
    Node2 *p = head;
    while (p != NULL) { f << p->key << "\n"; p = p->next; }
    f.close();
}

void destroy_list2(Node2 *&head, Node2 *&tail) {
    Node2 *p = head;
    while (p != NULL) { Node2 *next = p->next; delete p; p = next; }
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
   main — сценарий 1–12 для обоих списков
   ============================================================ */
int main() {
    setlocale(LC_ALL, ".65001");

    int n, key, pos, target, k, start;

    /* ============ ОДНОНАПРАВЛЕННЫЙ СПИСОК ============ */
    cout << "########## ОДНОНАПРАВЛЕННЫЙ СПИСОК ##########\n";

    Node1 *head1 = NULL;
    cout << "Введите количество элементов: ";
    cin >> n;
    create_list1(head1, n);
    cout << "Исходный список: ";
    print_list1(head1);

    cout << "\n1) Добавить в начало. Введите ключ: ";
    cin >> key; prepend1(head1, key);
    cout << "После: "; print_list1(head1);

    cout << "\n2) Добавить в конец. Введите ключ: ";
    cin >> key; add_end1(head1, key);
    cout << "После: "; print_list1(head1);

    cout << "\n3) Добавить по индексу. Введите индекс и ключ: ";
    cin >> pos >> key; insert_at1(head1, pos, key);
    cout << "После: "; print_list1(head1);

    cout << "\n4) Добавить перед каждым элементом со значением. Введите target и ключ: ";
    cin >> target >> key; insert_before_value1(head1, target, key);
    cout << "После: "; print_list1(head1);

    cout << "\n5) Добавить после каждого элемента со значением. Введите target и ключ: ";
    cin >> target >> key; insert_after_value1(head1, target, key);
    cout << "После: "; print_list1(head1);

    cout << "\n6) Удалить k элементов с индекса. Введите индекс и k: ";
    cin >> start >> k; remove_k_from_index1(head1, start, k);
    cout << "После: "; print_list1(head1);

    cout << "\n7) Добавить k элементов с индекса. Введите индекс и k: ";
    cin >> start >> k; add_k_from_index1(head1, start, k);
    cout << "После: "; print_list1(head1);

    cout << "\n8) Сортировка вставками (пошаговый вывод):\n";
    sort_insertion1(head1);
    cout << "Отсортированный список: "; print_list1(head1);

    cout << "\n9) Удалить k элементов из конца. Введите k: ";
    cin >> k; delete_from_end1(head1, k);
    cout << "После: "; print_list1(head1);

    save_to_file1(head1, "list1.txt");
    cout << "\n10) Список записан в list1.txt\n";
    destroy_list1(head1);
    cout << "После уничтожения: "; print_list1(head1);

    load_from_file1(head1, "list1.txt");
    cout << "\n11) После восстановления: "; print_list1(head1);

    destroy_list1(head1);
    cout << "\n12) Список уничтожен.\n";

    /* ============ ДВУНАПРАВЛЕННЫЙ СПИСОК ============ */
    cout << "\n########## ДВУНАПРАВЛЕННЫЙ СПИСОК ##########\n";

    Node2 *head2 = NULL, *tail2 = NULL;
    cout << "Введите количество элементов: ";
    cin >> n;
    create_list2(head2, tail2, n);
    cout << "Исходный список: ";
    print_list2(head2);

    cout << "\n1) Добавить в начало. Введите ключ: ";
    cin >> key; prepend2(head2, tail2, key);
    cout << "После: "; print_list2(head2);

    cout << "\n2) Добавить в конец. Введите ключ: ";
    cin >> key; add_end2(head2, tail2, key);
    cout << "После: "; print_list2(head2);

    cout << "\n3) Добавить по индексу. Введите индекс и ключ: ";
    cin >> pos >> key; insert_at2(head2, tail2, pos, key);
    cout << "После: "; print_list2(head2);

    cout << "\n4) Добавить перед каждым элементом со значением. Введите target и ключ: ";
    cin >> target >> key; insert_before_value2(head2, tail2, target, key);
    cout << "После: "; print_list2(head2);

    cout << "\n5) Добавить после каждого элемента со значением. Введите target и ключ: ";
    cin >> target >> key; insert_after_value2(head2, tail2, target, key);
    cout << "После: "; print_list2(head2);

    cout << "\n6) Удалить k элементов с индекса. Введите индекс и k: ";
    cin >> start >> k; remove_k_from_index2(head2, tail2, start, k);
    cout << "После: "; print_list2(head2);

    cout << "\n7) Добавить k элементов с индекса. Введите индекс и k: ";
    cin >> start >> k; add_k_from_index2(head2, tail2, start, k);
    cout << "После: "; print_list2(head2);

    cout << "\n8) Сортировка вставками (пошаговый вывод):\n";
    sort_insertion2(head2, tail2);
    cout << "Отсортированный список: "; print_list2(head2);

    cout << "\n9) Удалить k элементов из конца. Введите k: ";
    cin >> k; delete_from_end2(head2, tail2, k);
    cout << "После: "; print_list2(head2);

    save_to_file2(head2, "list2.txt");
    cout << "\n10) Список записан в list2.txt\n";
    destroy_list2(head2, tail2);
    cout << "После уничтожения: "; print_list2(head2);

    load_from_file2(head2, tail2, "list2.txt");
    cout << "\n11) После восстановления: "; print_list2(head2);

    destroy_list2(head2, tail2);
    cout << "\n12) Список уничтожен.\n";

    return 0;
}