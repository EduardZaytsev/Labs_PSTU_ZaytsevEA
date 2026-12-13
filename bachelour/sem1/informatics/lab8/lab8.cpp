#include <iostream>
#include <cstdio>
#include <cstring>
using namespace std;

// ---------- структура ----------
struct Info {
    char media[40];   // носитель
    double volume;    // объём
    char title[60];   // название
    char author[40];  // автор
};

const char* FILE_NAME = "info.dat";
const char* TMP_NAME  = "tmp.dat";

// ---------- вывод одной записи ----------
void printOne(const Info& e) {
    cout << "  Носитель: " << e.media
         << " | Объём: "  << e.volume
         << " | Название: " << e.title
         << " | Автор: "  << e.author << "\n";
}

// ---------- печать всего файла (по одной структуре через fread) ----------
void printFile() {
    FILE* f = fopen(FILE_NAME, "rb");
    if (!f) { perror("Ошибка открытия файла для чтения"); return; }

    Info e;
    int i = 0;
    cout << "\n--- Содержимое файла ---\n";
    while (fread(&e, sizeof(Info), 1, f) == 1) {   // по одной структуре
        cout << "[" << i++ << "]";
        printOne(e);
    }
    if (i == 0) cout << "  (файл пуст)\n";
    cout << "------------------------\n";
    fclose(f);
}

// ---------- ПУНКТ 1: формирование ОДНОЙ структуры ----------
Info inputOne() {
    Info e;
    cout << "  Носитель: "; cin.getline(e.media, 40);
    cout << "  Объём: ";    cin >> e.volume; cin.ignore();
    cout << "  Название: "; cin.getline(e.title, 60);
    cout << "  Автор: ";    cin.getline(e.author, 40);
    return e;
}

// ---------- ПУНКТ 1 + 2: формирование файла ----------
void createFile() {
    FILE* f = fopen(FILE_NAME, "wb");
    if (!f) { perror("Ошибка открытия файла для записи"); return; }

    int n;
    do {
        cout << "Сколько записей ввести? (не менее 5): ";
        cin >> n;
        cin.ignore();
        if (n < 5) cout << "Нужно не менее 5 записей. Повторите.\n";
    } while (n < 5);

    for (int i = 0; i < n; i++) {
        cout << "\nЗапись #" << i << "\n";
        Info e = inputOne();                            // функция одной структуры
        if (fwrite(&e, sizeof(Info), 1, f) != 1) {      // по одной структуре
            perror("Ошибка записи");
            fclose(f);
            return;
        }
    }
    fclose(f);
    cout << "Файл сформирован.\n";
}

// ---------- ПУНКТ 4: удаление через вспомогательный файл ----------
bool deleteByVolume(double vol) {
    FILE* fin = fopen(FILE_NAME, "rb");
    if (!fin) { perror("Ошибка открытия исходного файла"); return false; }
    FILE* fout = fopen(TMP_NAME, "wb");
    if (!fout) { perror("Ошибка открытия вспомогательного файла"); fclose(fin); return false; }

    Info e;
    bool deleted = false;
    int idx = 0, removedIdx = -1;

    while (fread(&e, sizeof(Info), 1, fin) == 1) {
        if (!deleted && e.volume == vol) {      // первый с заданным объёмом
            deleted = true;
            removedIdx = idx;
        } else {
            if (fwrite(&e, sizeof(Info), 1, fout) != 1) {
                perror("Ошибка записи во вспомогательный файл");
                fclose(fin); fclose(fout);
                return false;
            }
        }
        idx++;
    }
    fclose(fin);
    fclose(fout);

    if (!deleted) {
        remove(TMP_NAME);
        cout << "Элемент с объёмом " << vol << " не найден.\n";
        return false;
    }

    remove(FILE_NAME);
    if (rename(TMP_NAME, FILE_NAME) != 0) {
        perror("Ошибка переименования файла");
        return false;
    }
    cout << "Удалён элемент с объёмом " << vol << " (индекс " << removedIdx << ").\n";
    return true;
}

// ---------- ПУНКТ 4: добавление через вспомогательный файл ----------
bool insertBefore(int pos, const Info& e) {
    // сначала посчитать, сколько записей в файле
    FILE* fcnt = fopen(FILE_NAME, "rb");
    if (!fcnt) { perror("Ошибка открытия исходного файла"); return false; }
    fseek(fcnt, 0, SEEK_END);
    int n = (int)(ftell(fcnt) / sizeof(Info));
    fclose(fcnt);

    if (pos < 0 || pos > n) {
        cout << "Номер " << pos << " вне диапазона (0.." << n << ").\n";
        return false;
    }

    FILE* fin = fopen(FILE_NAME, "rb");
    if (!fin) { perror("Ошибка открытия исходного файла"); return false; }
    FILE* fout = fopen(TMP_NAME, "wb");
    if (!fout) { perror("Ошибка открытия вспомогательного файла"); fclose(fin); return false; }

    Info cur;
    int idx = 0;
    bool inserted = false;

    while (fread(&cur, sizeof(Info), 1, fin) == 1) {
        if (idx == pos && !inserted) {                 // вставить перед pos
            if (fwrite(&e, sizeof(Info), 1, fout) != 1) {
                perror("Ошибка записи");
                fclose(fin); fclose(fout);
                return false;
            }
            inserted = true;
        }
        if (fwrite(&cur, sizeof(Info), 1, fout) != 1) {
            perror("Ошибка записи");
            fclose(fin); fclose(fout);
            return false;
        }
        idx++;
    }
    // если pos == n (вставка в конец) — inserted ещё false
    if (!inserted && pos == n) {
        if (fwrite(&e, sizeof(Info), 1, fout) != 1) {
            perror("Ошибка записи");
            fclose(fin); fclose(fout);
            return false;
        }
    }
    fclose(fin);
    fclose(fout);

    remove(FILE_NAME);
    if (rename(TMP_NAME, FILE_NAME) != 0) {
        perror("Ошибка переименования файла");
        return false;
    }
    cout << "Элемент вставлен перед индексом " << pos << ".\n";
    return true;
}

// ---------- main ----------
int main() {
    createFile();
    printFile();

    double vol;
    cout << "\nВведите объём для удаления: ";
    cin >> vol;
    deleteByVolume(vol);
    printFile();

    int pos;
    cout << "\nПеред каким номером вставить элемент? ";
    cin >> pos;
    cin.ignore();                       // съесть '\n' перед getline
    cout << "Введите данные нового элемента:\n";
    Info e = inputOne();
    insertBefore(pos, e);
    printFile();

    return 0;
}