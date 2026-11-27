# Домашнее задание к работе 13

## Условие задач

<img width="1210" height="108" alt="image" src="https://github.com/user-attachments/assets/69e37b63-52c2-4808-9cd0-163799a0f183" />

<img width="1180" height="92" alt="image" src="https://github.com/user-attachments/assets/6944efdb-49bb-44d4-9d7e-e659918cdbc0" />

<img width="952" height="88" alt="image" src="https://github.com/user-attachments/assets/d896a6c6-4552-410a-b1af-fd6c68563995" />




## 1. Алгоритм и блок-схема.

### Алгоритм

1. **Начало**
2. **Объявление и инициализация переменных:**
   - Настроить русскую локаль (`setlocale(LC_ALL, "Russian")`).
   - Подготовить буфер строки `str[256]`, строки текущего и предыдущего слов (`cur_word[128]`, `prev_word[128]`) и флаги состояния (`w_pos`, `in_word`, `cur_is_upper`, `prev_is_upper`, `found`).
3. **Ввод и подготовка строки:**
   - Считать строку с помощью `fgets` и удалить символ переноса строки `\n`.
4. **Посимвольный обход строки в цикле (`i = 0` до конца `str`):**
   - Если текущий символ — пробел (`' '`) или табуляция (`'\t'`) и `in_word == 1`:
     - Завершить текущее слово символом `'\0'`.
     - Проверить условие `prev_is_upper == 1 && cur_is_upper == 1`: если истинно, вывести пару слов, установить `found = 1` и прервать цикл (`break`).
     - Сохранить текущее слово и его признак заглавной буквы в `prev_word` и `prev_is_upper`, сбросить состояние текущего слова.
   - Иначе (символ не разделитель):
     - Если `in_word == 0`, установить `in_word = 1` и определить `cur_is_upper = is_upper_letter(c)`.
     - Добавить символ в `cur_word` и увеличить `w_pos`.
5. **Проверка последнего слова после завершения цикла:**
   - Если `found == 0` и `in_word == 1`, завершить `cur_word` и проверить пару `prev_is_upper == 1 && cur_is_upper == 1`.
6. **Итоговый вывод при отсутствии совпадений:**
   - Если `found == 0`, вывести сообщение о том, что пара соседних слов с большой буквы не найдена.
7. **Конец**

### Блок-схема

<img width="757" height="3945" alt="_лаба13 drawio" src="https://github.com/user-attachments/assets/2f321d37-1808-4a7b-bd06-7916f3a1ec23" />


## 2. Реализация программы

```c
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

```


## 3. Результаты работы программы

<img width="1164" height="84" alt="image" src="https://github.com/user-attachments/assets/f2a82eca-e38b-4c0e-9682-f38163046c6e" />

<img width="1214" height="100" alt="image" src="https://github.com/user-attachments/assets/3bcaa2b5-9638-4586-ab82-aba96a3fb980" />



## 4. Информация о разработчике

Плахута Александр Андреевич, бТИИ-262
