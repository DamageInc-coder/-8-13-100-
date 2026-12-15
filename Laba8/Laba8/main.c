//Удалить предпоследнее слово в строке (только указатели, без строковых библиотек)

#include <stdio.h>

#define MAXLINE 1000

void process_line(char *buffer) {
    char *in_ptr = buffer;
    char *word_starts[100];
    char *word_ends[100];
    int word_count = 0;
    int in_word = 0;

    while (*in_ptr != '\0') {
        if (*in_ptr == ' ' || *in_ptr == '.' || *in_ptr == ',' || *in_ptr == '\n') {
            if (in_word) {
                word_ends[word_count - 1] = in_ptr;
                in_word = 0;
            }
        } else {
            if (!in_word) {
                word_starts[word_count] = in_ptr;
                word_count++;
                in_word = 1;
            }
        }
        in_ptr = in_ptr + 1;
    }

    if (in_word && word_count > 0) {
        word_ends[word_count - 1] = in_ptr;
    }

    if (word_count < 2) {
        return;
    }

    char *start = word_starts[word_count - 2];
    char *end = word_ends[word_count - 2];

    char *dest = start;
    char *src = end;

    while (*src != '\0') {
        *dest = *src;
        dest++;
        src++;
    }
    *dest = '\0';

    if (start != buffer && *(start - 1) == ' ') {
        char *temp = start - 1;
        while (*temp != '\0') {
            *temp = *(temp + 1);
            temp++;
        }
    }
}

int main(void) {
    char line[MAXLINE];
    printf("Enter string: ");
    if (fgets(line, MAXLINE, stdin) != NULL) {
        process_line(line);
        printf("Result: %s", line);
    }
    return 0;
}
