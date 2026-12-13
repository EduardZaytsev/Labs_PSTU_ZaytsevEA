#include <stdio.h>
#include <string.h>

#define MAXLINE 1024

/* Длина одного символа UTF-8 по первому байту */
int utf8_char_len(const char *p) {
    unsigned char c = (unsigned char)p[0];
    if (c < 0x80) return 1;
    if ((c & 0xE0) == 0xC0) return 2;
    if ((c & 0xF0) == 0xE0) return 3;
    if ((c & 0xF8) == 0xF0) return 4;
    return 1;
}

/* Приведение одного символа UTF-8 к нижнему регистру.
   out — буфер минимум 3 байта. */
void to_lower_utf8(const char *in, char *out) {
    unsigned char b1 = (unsigned char)in[0];

    /* латинские A–Z */
    if (b1 >= 'A' && b1 <= 'Z') {
        out[0] = (char)(b1 + 0x20);
        out[1] = '\0';
        return;
    }

    /* не кириллица — копируем как есть */
    if (b1 != 0xD0) {
        out[0] = in[0];
        out[1] = in[1];
        out[2] = '\0';
        return;
    }

    /* кириллица UTF-8: 2 байта, первый 0xD0 */
    unsigned char b2 = (unsigned char)in[1];
    out[0] = in[0];
    out[1] = in[1];

    if (b2 >= 0x90 && b2 <= 0x9F) {        /* А–П -> а–п */
        out[1] = (char)(b2 + 0x20);
    } else if (b2 >= 0xA0 && b2 <= 0xAF) { /* Р–Я -> р–я */
        out[0] = (char)0xD1;
        out[1] = (char)(b2 - 0x20);
    } else if (b2 == 0x81) {               /* Ё -> ё */
        out[0] = (char)0xD1;
        out[1] = (char)0x91;
    }
    out[2] = '\0';
}

/* Сравнение первых символов двух слов без учёта регистра */
int same_first_char_ci(const char *a, const char *b) {
    int la = utf8_char_len(a);
    int lb = utf8_char_len(b);
    if (la != lb) return 0;

    char ca[5], cb[5];
    to_lower_utf8(a, ca);
    to_lower_utf8(b, cb);
    return memcmp(ca, cb, la) == 0;
}

int main(void) {
    FILE *in = fopen("F1.txt", "r");
    FILE *out = fopen("F2.txt", "w");
    if (!in || !out) {
        printf("Ошибка открытия файла\n");
        if (in) fclose(in);
        if (out) fclose(out);
        return 1;
    }

    char line[MAXLINE];
    while (fgets(line, MAXLINE, in) != NULL) {
        char copy[MAXLINE];
        strcpy(copy, line);

        char *words[MAXLINE];
        int count = 0;

        char *p = strtok(copy, " \t\n\r");
        while (p != NULL) {
            words[count++] = p;
            p = strtok(NULL, " \t\n\r");
        }

        int has_same_start = 0;
        for (int i = 0; i < count && !has_same_start; i++) {
            for (int j = i + 1; j < count; j++) {
                if (same_first_char_ci(words[i], words[j])) {
                    has_same_start = 1;
                    break;
                }
            }
        }

        if (!has_same_start)
            fputs(line, out);
    }

    fclose(in);
    fclose(out);
    return 0;
}