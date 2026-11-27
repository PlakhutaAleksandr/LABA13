#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <locale.h>

int main() {
    setlocale(LC_ALL, "Russian");

    char name[50];
    char greeting[64];

    puts("Пожалуйста, введите ваше имя: ");
    scanf("%49s", name);

    strcpy(greeting, "Привет, ");

    for (int i = 0; name[i] != '\0'; i++) {
        name[i] = toupper(name[i]);
    }

    strcat(greeting, name);

    while (strlen(greeting) < 40) strcat(greeting, "!");

    puts(greeting);
    printf("\n");

    return 0;
}