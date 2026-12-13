#include <iostream>
#include <clocale>
using namespace std;

// Вход: указатель на символ UTF-8 (1 или 2 байта), выход: буфер >= 3 байт
void toLowerUtf8(const char* in, char* out) {
    unsigned char b1 = (unsigned char)in[0];

    // --- английские A–Z (1 байт) ---
    if (b1 >= 'A' && b1 <= 'Z') {
        out[0] = (char)(b1 + 0x20);
        out[1] = '\0';
        return;
    }

    // --- не кириллица: копируем как есть (1 или 2 байта) ---
    if (b1 != 0xD0) {
        out[0] = in[0];
        out[1] = in[1];      // если символ 1-байтовый, in[1]=='\0' — это ок
        out[2] = '\0';
        return;
    }

    // --- кириллица UTF-8: 2 байта, первый 0xD0 ---
    unsigned char b2 = (unsigned char)in[1];
    out[0] = in[0];
    out[1] = in[1];

    if (b2 >= 0x90 && b2 <= 0x9F) {        // А–П : D0 90–9F -> D0 B0–BF
        out[1] = (char)(b2 + 0x20);
    } else if (b2 >= 0xA0 && b2 <= 0xAF) { // Р–Я : D0 A0–AF -> D1 80–8F
        out[0] = (char)0xD1;
        out[1] = (char)(b2 - 0x20);
    } else if (b2 == 0x81) {               // Ё : D0 81 -> D1 91
        out[0] = (char)0xD1;
        out[1] = (char)0x91;
    }
    out[2] = '\0';
}

// Длина одного символа UTF-8 по первому байту
int utf8CharLen(const char* p) {
    unsigned char c = (unsigned char)p[0];
    if (c < 0x80) return 1;        // ASCII
    if ((c & 0xE0) == 0xC0) return 2;  // 110xxxxx
    if ((c & 0xF0) == 0xE0) return 3;  // 1110xxxx
    if ((c & 0xF8) == 0xF0) return 4;  // 11110xxx
    return 1;                       // некорректный байт — считаем 1
}

// Проверка слова (len — длина в БАЙТАХ) на палиндром с учётом UTF-8
bool isPalindrome(const char *word, int len) {
    int i = 0, j = len - 1;

    while (i < j) {
        // длина символа слева
        int li = utf8CharLen(word + i);
        // если символ слева «пересекается» с правым указателем — центр, выходим
        if (i + li > j + 1) break;

        // найти начало символа справа: отступаем назад, пока байт — продолжение (10xxxxxx)
        while (j > i && ((unsigned char)word[j] & 0xC0) == 0x80) j--;
        int lj = utf8CharLen(word + j);

        // сравнить символы в нижнем регистре
        char li1[3], lj1[3];
        toLowerUtf8(word + i, li1);
        toLowerUtf8(word + j, lj1);

        // сравнить посимвольно (оба — либо 1 байт, либо 2 байта + '\0')
        if (li1[0] != lj1[0]) return false;
        if (li1[1] != lj1[1]) return false;  // если один 1-байтовый, у него li1[1]=='\0'

        i += li;
        j--;            // j указывает на последний байт символа; после декремента — предыдущий
        // (продолжения справа отбросятся в начале следующей итерации)
    }
    return true;
}

int main() {
    setlocale(LC_ALL, ".65001");
    char s[256];

    cout << "Введите строку на русском (не более 255 символов):\n";
    cin.getline(s, 256);
    cout << "\nСлова-палиндромы:\n";
    int count = 0;
    int i = 0;
    bool flag = false;
    while (s[i] != '\0') {
        // пропустить пробелы и прочие разделители
        while (s[i] == ' ' || s[i] == '.' || s[i] == ',') i++;

        if (s[i] == '\0') flag = true;
        if (!flag) {
            int j = i;
            // слово — до пробела или прочtего разделителя
            while (s[i] != '\0' && s[i] != ' ' && s[i] != '.' && s[i] != ',') i++;
            int len = i - j;
            cout << "Проверяем слово: ";
            for (int k = j; k < i; k++) cout << s[k];
            cout << " -> ";

            if (isPalindrome(s + j, len)) {
                cout << "ПАЛИНДРОМ\n";
                count++;
            } else {
                cout << "нет\n";
            }
        }
    }

    if (count == 0) cout << "\n(палиндромов не найдено)\n";
    else cout << "\nВсего найдено: " << count << endl;

    return 0;
}