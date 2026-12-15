//Скопировать файл, удалив в каждой строке предпоследнее слово
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXLINE 1024

int is_separator(unsigned char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r' ||
           c == '.' || c == ',' || c == ';' || c == ':' ||
           c == '!' || c == '?' || c == '/' || c == '\\' ||
           c == '-' || c == '(' || c == ')' || c == '"' ||
           c == '\'' || c == 0xB9;
}

void remove_penultimate_word(char *line) {
    char *word_starts[256];
    char *word_ends[256];
    int word_count = 0;
    int in_word = 0;

    char *ptr = line;

    while (*ptr != '\0' && *ptr != '\n' && *ptr != '\r') {
        unsigned char uc = (unsigned char)*ptr;
        if (!is_separator(uc)) {
            if (!in_word) {
                word_starts[word_count] = ptr;
                word_count++;
                in_word = 1;
            }
        } else {
            if (in_word) {
                word_ends[word_count - 1] = ptr;
                in_word = 0;
            }
        }
        ptr++;
    }

    if (in_word && word_count > 0) {
        word_ends[word_count - 1] = ptr;
    }

    if (word_count < 2) {
        return;
    }

    char *start = word_starts[word_count - 2];
    char *end = word_ends[word_count - 2];

    char *dest = start;
    char *src = end;

    while (*src != '\0' && *src != '\n' && *src != '\r') {
        *dest = *src;
        dest++;
        src++;
    }
    *dest = '\0';

    if (start != line && *(start - 1) == ' ') {
        char *temp = start - 1;
        while (*temp != '\0') {
            *temp = *(temp + 1);
            temp++;
        }
    }
}

int main(void) {
    FILE *fpin = fopen("input.txt", "rt");
    if (fpin == NULL) {
        printf("Error: Cannot open input.txt\n");
        system("pause");
        return 1;
    }

    FILE *fpout = fopen("output.txt", "wt");
    if (fpout == NULL) {
        printf("Error: Cannot open output.txt\n");
        fclose(fpin);
        system("pause");
        return 1;
    }

    char line[MAXLINE];

    while (fgets(line, MAXLINE, fpin) != NULL) {
        remove_penultimate_word(line);
        if (line[0] != '\0' && line[0] != '\n' && line[0] != '\r') {
            fputs(line, fpout);
            if (line[strlen(line) - 1] != '\n') {
                fputs("\n", fpout);
            }
        }
    }

    fclose(fpin);
    fclose(fpout);

    printf("Processing complete. Opening output.txt...\n");
    system("notepad output.txt");
    return 0;
}
