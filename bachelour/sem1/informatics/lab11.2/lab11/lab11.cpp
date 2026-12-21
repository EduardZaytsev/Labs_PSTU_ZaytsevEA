#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <vector>
#include <string>
using namespace std;

/* ============================================================
   Структура записи (вариант 10)
   ============================================================ */
struct Person {
    char fio[64];        // ФИО
    char passport[16];   // № паспорта
    char phone[16];      // № телефона (ключ)
    bool deleted;        // флаг логического удаления
};

/* ============================================================
   Хэш-функция: H(k) = [M * (k * A mod 1)]
   k — числовое значение ключа (сумма кодов символов строки),
   A — константа 0 < A < 1 (используем золотое сечение 0.6180339887),
   M — размер таблицы.
   ============================================================ */
int hash_func(const char *key, int M) {
    long k = 0;
    for (int i = 0; key[i] != '\0'; i++)
        k += (unsigned char)key[i];          // числовое значение ключа
    double A = 0.6180339887;                 // 0 < A < 1
    double frac = k * A - floor(k * A);      // дробная часть (k*A mod 1)
    return (int)(M * frac) % M;
}

/* ============================================================
   Хэш-таблица с открытой адресацией (линейное опробование)
   ============================================================ */
struct HashTable {
    Person **table;     // массив указателей на записи
    int size;           // размер таблицы
    int count;          // количество занятых ячеек
    int collisions;     // счётчик коллизий
};

HashTable* create_hash_table(int size) {
    HashTable *ht = new HashTable;
    ht->size = size;
    ht->count = 0;
    ht->collisions = 0;
    ht->table = new Person*[size];
    for (int i = 0; i < size; i++) ht->table[i] = NULL;
    return ht;
}

void destroy_hash_table(HashTable *ht) {
    for (int i = 0; i < ht->size; i++) {
        if (ht->table[i] != NULL) delete ht->table[i];
    }
    delete[] ht->table;
    delete ht;
}

/* Вставка записи в хэш-таблицу.
   Если ячейка занята — линейное опробование: (h + i) % size. */
void insert_hash(HashTable *ht, Person *p) {
    int h = hash_func(p->phone, ht->size);
    int i = 0;
    while (i < ht->size && ht->table[(h + i) % ht->size] != NULL &&
           !ht->table[(h + i) % ht->size]->deleted) {
        ht->collisions++;
        i++;
    }
    if (i < ht->size) {
        ht->table[(h + i) % ht->size] = p;
        ht->count++;
    }
}

/* Поиск по ключу (№ телефона) */
Person* search_hash(HashTable *ht, const char *key) {
    int h = hash_func(key, ht->size);
    int i = 0;
    while (i < ht->size) {
        Person *p = ht->table[(h + i) % ht->size];
        if (p == NULL) return NULL;               // пустая ячейка — стоп
        if (!p->deleted && strcmp(p->phone, key) == 0)
            return p;
        i++;
    }
    return NULL;
}

/* ============================================================
   Вспомогательный список (для операций с файлом)
   ============================================================ */
struct ListNode {
    Person data;
    ListNode *next;
};

ListNode* create_list() { return NULL; }

void append_list(ListNode *&head, const Person &p) {
    ListNode *node = new ListNode;
    node->data = p;
    node->next = NULL;
    if (head == NULL) { head = node; return; }
    ListNode *cur = head;
    while (cur->next != NULL) cur = cur->next;
    cur->next = node;
}

void insert_list_at(ListNode *&head, int pos, const Person &p) {
    ListNode *node = new ListNode;
    node->data = p;
    node->next = NULL;
    if (pos <= 0 || head == NULL) {
        node->next = head;
        head = node;
        return;
    }
    ListNode *cur = head;
    int i = 0;
    while (cur->next != NULL && i < pos - 1) { cur = cur->next; i++; }
    node->next = cur->next;
    cur->next = node;
}

/* Удаление по номеру (логическое: ставим deleted = true) */
void delete_by_index(ListNode *head, int pos, vector<Person> &undo) {
    ListNode *cur = head;
    int i = 0;
    while (cur != NULL && i < pos) { cur = cur->next; i++; }
    if (cur != NULL) {
        undo.push_back(cur->data);
        cur->data.deleted = true;
    }
}

/* Удаление по ключу (№ телефона), логическое */
void delete_by_key(ListNode *head, const char *key, vector<Person> &undo) {
    ListNode *cur = head;
    while (cur != NULL) {
        if (!cur->data.deleted && strcmp(cur->data.phone, key) == 0) {
            undo.push_back(cur->data);
            cur->data.deleted = true;
            return;
        }
        cur = cur->next;
    }
}

/* Восстановление последнего удаления */
void undo_delete(ListNode *head, vector<Person> &undo) {
    if (undo.empty()) return;
    Person last = undo.back();
    undo.pop_back();
    ListNode *cur = head;
    while (cur != NULL) {
        if (strcmp(cur->data.phone, last.phone) == 0) {
            cur->data.deleted = false;
            return;
        }
        cur = cur->next;
    }
}

/* ============================================================
   Работа с файлом
   ============================================================ */
void save_to_file(ListNode *head, const char *filename) {
    ofstream f(filename, ios::binary);
    if (!f) { cout << "Ошибка открытия файла для записи\n"; return; }
    ListNode *cur = head;
    while (cur != NULL) {
        if (!cur->data.deleted)
            f.write((char*)&cur->data, sizeof(Person));
        cur = cur->next;
    }
    f.close();
}

void load_from_file(ListNode *&head, const char *filename) {
    head = NULL;
    ifstream f(filename, ios::binary);
    if (!f) { cout << "Ошибка открытия файла для чтения\n"; return; }
    Person p;
    while (f.read((char*)&p, sizeof(Person))) {
        p.deleted = false;
        append_list(head, p);
    }
    f.close();
}

/* ============================================================
   Генератор случайных записей
   ============================================================ */
void generate_persons(ListNode *&head, int n) {
    const char *names[] = {"Иванов", "Петров", "Сидоров", "Кузнецов",
                           "Смирнов", "Попов", "Васильев", "Морозов"};
    const char *initials[] = {"А.А.", "Б.Б.", "В.В.", "Г.Г.", "Д.Д."};
    srand((unsigned)time(NULL));
    for (int i = 0; i < n; i++) {
        Person p;
        sprintf(p.fio, "%s %s", names[rand() % 8], initials[rand() % 5]);
        sprintf(p.passport, "%04d %06d", 1000 + rand() % 9000, rand() % 1000000);
        sprintf(p.phone, "8%010d", (long long)rand() * rand() % 10000000000LL);
        p.deleted = false;
        append_list(head, p);
    }
}

/* ============================================================
   Построение хэш-таблицы из списка и подсчёт коллизий
   ============================================================ */
HashTable* build_table(ListNode *head, int size) {
    HashTable *ht = create_hash_table(size);
    ListNode *cur = head;
    while (cur != NULL) {
        if (!cur->data.deleted) {
            Person *p = new Person;
            *p = cur->data;
            insert_hash(ht, p);
        }
        cur = cur->next;
    }
    return ht;
}

/* ============================================================
   main — меню
   ============================================================ */
int main() {
    setlocale(LC_ALL, "Russian");

    ListNode *list = create_list();
    vector<Person> undo_stack;
    int choice;

    do {
        cout << "\n=== МЕНЮ ===\n";
        cout << "1. Сгенерировать 100 записей\n";
        cout << "2. Показать список\n";
        cout << "3. Добавить запись в начало/конец/позицию\n";
        cout << "4. Удалить по номеру\n";
        cout << "5. Удалить по ключу (телефону)\n";
        cout << "6. Отменить последнее удаление\n";
        cout << "7. Сохранить в файл\n";
        cout << "8. Загрузить из файла\n";
        cout << "9. Поиск по телефону (хэш-таблица)\n";
        cout << "10. Подсчёт коллизий для M=40, 75, 90\n";
        cout << "0. Выход\n";
        cout << "Выбор: ";
        cin >> choice;

        switch (choice) {
        case 1:
            generate_persons(list, 100);
            cout << "Сгенерировано 100 записей.\n";
            break;
        case 2: {
            ListNode *cur = list;
            int idx = 0;
            while (cur != NULL) {
                cout << idx++ << ": " << cur->data.fio
                     << " | " << cur->data.passport
                     << " | " << cur->data.phone
                     << (cur->data.deleted ? " [УДАЛЕНО]" : "") << "\n";
                cur = cur->next;
            }
            break;
        }
        case 3: {
            Person p;
            cout << "ФИО: "; cin.ignore(); cin.getline(p.fio, 64);
            cout << "Паспорт: "; cin.getline(p.passport, 16);
            cout << "Телефон: "; cin.getline(p.phone, 16);
            p.deleted = false;
            int mode, pos;
            cout << "1 — в начало, 2 — в конец, 3 — на позицию: ";
            cin >> mode;
            if (mode == 1) insert_list_at(list, 0, p);
            else if (mode == 2) append_list(list, p);
            else {
                cout << "Позиция: "; cin >> pos;
                insert_list_at(list, pos, p);
            }
            cout << "Добавлено.\n";
            break;
        }
        case 4: {
            int pos;
            cout << "Номер записи для удаления: "; cin >> pos;
            delete_by_index(list, pos, undo_stack);
            cout << "Удалено (логически).\n";
            break;
        }
        case 5: {
            char key[16];
            cout << "Телефон для удаления: "; cin.ignore(); cin.getline(key, 16);
            delete_by_key(list, key, undo_stack);
            cout << "Удалено (логически).\n";
            break;
        }
        case 6:
            undo_delete(list, undo_stack);
            cout << "Последнее удаление отменено.\n";
            break;
        case 7:
            save_to_file(list, "persons.bin");
            cout << "Сохранено в persons.bin\n";
            break;
        case 8:
            load_from_file(list, "persons.bin");
            cout << "Загружено из persons.bin\n";
            break;
        case 9: {
            char key[16];
            cout << "Телефон для поиска: "; cin.ignore(); cin.getline(key, 16);
            HashTable *ht = build_table(list, 90);
            Person *p = search_hash(ht, key);
            if (p) cout << "Найдено: " << p->fio << " | " << p->phone << "\n";
            else   cout << "Не найдено.\n";
            destroy_hash_table(ht);
            break;
        }
        case 10: {
            int sizes[] = {40, 75, 90};
            for (int s : sizes) {
                HashTable *ht = build_table(list, s);
                cout << "M = " << s << ": коллизий = " << ht->collisions
                     << ", занято = " << ht->count << "\n";
                destroy_hash_table(ht);
            }
            break;
        }
        case 0:
            cout << "Выход.\n";
            break;
        default:
            cout << "Неверный выбор.\n";
        }
    } while (choice != 0);

    /* Освобождение списка */
    ListNode *cur = list;
    while (cur != NULL) {
        ListNode *next = cur->next;
        delete cur;
        cur = next;
    }

    return 0;
}