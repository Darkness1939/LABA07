#include <ctype.h>
#include "text_processing.h"

/* Считает, сколько в строке символов каждого вида */
void count_symbols(const char text[], int *letters, int *digits,
                   int *spaces, int *puncts, int *others)
{
    *letters = 0;
    *digits = 0;
    *spaces = 0;
    *puncts = 0;
    *others = 0;

    for (int i = 0; text[i] != '\0'; i++)
    {
        unsigned char c = (unsigned char)text[i];

        if (isalpha(c))
        {
            (*letters)++;
        }
        else if (isdigit(c))
        {
            (*digits)++;
        }
        else if (isspace(c))
        {
            (*spaces)++;
        }
        else if (ispunct(c))
        {
            (*puncts)++;
        }
        else
        {
            (*others)++;
        }
    }
}

/* Возвращает 0 - всё хорошо, 1 - много слов, 2 - слишком длинное слово */
int check_words(const char text[])
{
    int words = 0;
    int length = 0;

    for (int i = 0; text[i] != '\0'; i++)
    {
        unsigned char c = (unsigned char)text[i];

        if (isalpha(c))
        {
            if (length == 0)
            {
                words++;
            }
            length++;

            if (words > MAX_WORDS)
            {
                return 1;
            }
            if (length > MAX_WORD_LEN)
            {
                return 2;
            }
        }
        else
        {
            length = 0;
        }
    }

    return 0;
}

/* Считает длину будущего результата, ничего не записывая */
int get_snake_length(const char text[])
{
    int length = 0;
    int was_separator = 0;

    for (int i = 0; text[i] != '\0'; i++)
    {
        unsigned char c = (unsigned char)text[i];

        if (isalpha(c))
        {
            if (was_separator == 1 && length > 0)
            {
                length++;    /* место для _ */
            }
            length++;        /* место для буквы */
            was_separator = 0;
        }
        else
        {
            was_separator = 1;
        }
    }

    return length;
}

/* Возвращает 1 - получилось, 0 - результат не помещается */
int to_snake_case(const char text[], char result[], int result_size)
{
    int j = 0;              /* куда писать в result */
    int was_separator = 0;  /* был ли разделитель перед буквой */

    /* +1 нужен для символа '\0' */
    if (get_snake_length(text) + 1 > result_size)
    {
        return 0;
    }

    for (int i = 0; text[i] != '\0'; i++)
    {
        unsigned char c = (unsigned char)text[i];

        if (isalpha(c))
        {
            if (was_separator == 1 && j > 0)
            {
                result[j] = '_';
                j++;
            }
            result[j] = (char)tolower(c);
            j++;
            was_separator = 0;
        }
        else
        {
            was_separator = 1;
        }
    }

    result[j] = '\0';
    return 1;
}
