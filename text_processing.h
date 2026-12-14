#ifndef TEXT_PROCESSING_H
#define TEXT_PROCESSING_H

/*
   Вариант 17. Преобразование в snake_case.

   Буква       - латинская буква a-z или A-Z.
   Слово       - несколько букв подряд.
   Разделитель - любой другой символ (пробел, дефис, цифра, знак).
*/

#define MAX_TEXT 1023      /* самая большая длина строки */
#define MAX_WORDS 100      /* больше всего слов в строке */
#define MAX_WORD_LEN 31    /* самая большая длина слова */

void count_symbols(const char text[], int *letters, int *digits,
                   int *spaces, int *puncts, int *others);
int check_words(const char text[]);
int get_snake_length(const char text[]);
int to_snake_case(const char text[], char result[], int result_size);

#endif
