#include <stdio.h>
#include <string.h>
#include <windows.h>
#include "text_processing.h"

int main(void)
{
    char text[MAX_TEXT + 2];    /* +1 для Enter и +1 для '\0' */
    char result[MAX_TEXT + 1];  /* +1 для '\0' */
    int letters, digits, spaces, puncts, others;

    SetConsoleOutputCP(CP_UTF8);    /* чтобы русский текст читался */

    printf("Введите строку:\n");

    if (fgets(text, (int)sizeof(text), stdin) == NULL)
    {
        printf("Ошибка: не удалось прочитать строку.\n");
        return 1;
    }

    size_t length = strlen(text);

    /* убираем Enter в конце строки */
    if (length > 0 && text[length - 1] == '\n')
    {
        text[length - 1] = '\0';
        length--;
    }

    if (length > MAX_TEXT)
    {
        /* дочитываем и выбрасываем остаток длинной строки */
        int ch = getchar();
        while (ch != '\n' && ch != EOF)
        {
            ch = getchar();
        }

        printf("Ошибка: строка длиннее %d символов.\n", MAX_TEXT);
        return 1;
    }

    int error = check_words(text);

    if (error == 1)
    {
        printf("Ошибка: слов больше %d.\n", MAX_WORDS);
        return 1;
    }
    if (error == 2)
    {
        printf("Ошибка: есть слово длиннее %d символа.\n", MAX_WORD_LEN);
        return 1;
    }

    count_symbols(text, &letters, &digits, &spaces, &puncts, &others);

    printf("\nИсходная строка: \"%s\"\n", text);
    printf("Букв: %d\n", letters);
    printf("Цифр: %d\n", digits);
    printf("Пробельных символов: %d\n", spaces);
    printf("Знаков пунктуации: %d\n", puncts);
    printf("Других символов: %d\n", others);

    if (to_snake_case(text, result, (int)sizeof(result)) == 0)
    {
        printf("Ошибка: результат не помещается в буфер.\n");
        return 1;
    }

    if (result[0] == '\0')
    {
        printf("Результат пуст: в строке нет слов.\n");
    }
    else
    {
        printf("Результат: \"%s\"\n", result);
    }

    return 0;
}
