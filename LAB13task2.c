#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <locale.h>

int main() {
    setlocale(LC_ALL, "Russian");

    char name[50];
    char mod_name[120];
    char greeting[140];
    int pos = 0;

    puts("Пожалуйста, введите ваше имя: ");
    scanf("%49s", name);

    for (int i = 0; name[i] != '\0'; i++) {
        mod_name[pos] = name[i];
        pos++;
        mod_name[pos] = ' ';
        pos++;
    }
    mod_name[pos] = '\0';

    strcpy(greeting, "Привет, ");
    strcat(greeting, mod_name);
    strcat(greeting, "!");

    puts(greeting);
    printf("\n");

    return 0;
}