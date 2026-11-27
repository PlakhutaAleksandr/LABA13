#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <locale.h>

int is_upper_letter(unsigned char c);

int main() {
    setlocale(LC_ALL, "Russian");

    char str[256];
    char cur_word[128] = "";
    char prev_word[128] = "";
    int w_pos = 0;
    int in_word = 0;
    int cur_is_upper = 0;
    int prev_is_upper = 0;
    int found = 0;

    printf("Введите строку: ");
    fgets(str, sizeof(str), stdin);
    str[strcspn(str, "\n")] = '\0';

    for (int i = 0; str[i] != '\0'; i++) {
        unsigned char c = (unsigned char)str[i];

        if (c == ' ' || c == '\t') {
            if (in_word == 1) {
                cur_word[w_pos] = '\0';

                if (prev_is_upper == 1 && cur_is_upper == 1) {
                    printf("Найдены два соседних слова с большой буквы: %s и %s\n", prev_word, cur_word);
                    found = 1;
                    break;
                }

                strcpy(prev_word, cur_word);
                prev_is_upper = cur_is_upper;

                in_word = 0;
                w_pos = 0;
                cur_is_upper = 0;
            }
        }
        else {
            if (in_word == 0) {
                in_word = 1;
                cur_is_upper = is_upper_letter(c);
            }
            cur_word[w_pos] = (char)c;
            w_pos++;
        }
    }

    if (found == 0 && in_word == 1) {
        cur_word[w_pos] = '\0';
        if (prev_is_upper == 1 && cur_is_upper == 1) {
            printf("Найдены два соседних слова с большой буквы: %s и %s\n", prev_word, cur_word);
            found = 1;
        }
    }

    if (found == 0) {
        printf("Двух соседних слов, начинающихся с большой буквы, не найдено.\n");
    }

    return 0;
}

int is_upper_letter(unsigned char c) {
    if (c >= 'A' && c <= 'Z') {
        return 1;
    }
    if (c >= 128 && c <= 159) {
        return 1;
    }
    if (c == 240) {
        return 1;
    }
    return 0;
}