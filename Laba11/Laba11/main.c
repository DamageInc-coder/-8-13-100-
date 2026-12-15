// Вывести на экран содержимое файла с программой на языке С, выделяя в строке все идентификаторы.
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <windows.h>

#define MAXLEN 1024
#define LETTER 1
#define NOT_THE_LETTER 0

int is_keyword(const char *word) {
    const char *keywords[] = {
        "auto", "break", "case", "char", "const", "continue", "default", "do",
        "double", "else", "enum", "extern", "float", "for", "goto", "if",
        "int", "long", "register", "return", "short", "signed", "sizeof",
        "static", "struct", "switch", "typedef", "union", "unsigned", "void",
        "volatile", "while", NULL
    };
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(word, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int is_identifier_start(char c) {
    return isalpha((unsigned char)c) || c == '_';
}

int is_identifier_char(char c) {
    return isalnum((unsigned char)c) || c == '_';
}

int main(void) {
    HANDLE hStdout = GetStdHandle(STD_OUTPUT_HANDLE);

    WORD defaultColor = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;
    WORD highlightColor = FOREGROUND_INTENSITY | FOREGROUND_GREEN;

    SetConsoleTextAttribute(hStdout, defaultColor);

    FILE *fp = fopen("input.c", "rt");
    if (fp == NULL) {
        printf("Error: Cannot open input.c\n");
        return 1;
    }

    char line[MAXLEN];
    char token[MAXLEN];

    while (fgets(line, MAXLEN, fp) != NULL) {
        int i = 0;
        while (line[i] != '\0') {
            if (is_identifier_start(line[i])) {
                int j = 0;
                while (line[i] != '\0' && is_identifier_char(line[i])) {
                    token[j++] = line[i++];
                }
                token[j] = '\0';

                if (!is_keyword(token)) {
                    SetConsoleTextAttribute(hStdout, highlightColor);
                } else {
                    SetConsoleTextAttribute(hStdout, defaultColor);
                }
                printf("%s", token);
            }
            else if (line[i] == '"') {
                SetConsoleTextAttribute(hStdout, defaultColor);
                putchar(line[i++]);
                while (line[i] != '\0' && line[i] != '"') {
                    if (line[i] == '\\' && line[i+1] != '\0') {
                        putchar(line[i++]);
                    }
                    putchar(line[i++]);
                }
                if (line[i] == '"') {
                    putchar(line[i++]);
                }
            }
            else if (line[i] == '/' && line[i+1] == '/') {
                SetConsoleTextAttribute(hStdout, defaultColor);
                while (line[i] != '\0') {
                    putchar(line[i++]);
                }
            }
            else {
                SetConsoleTextAttribute(hStdout, defaultColor);
                putchar(line[i++]);
            }
        }
    }

    SetConsoleTextAttribute(hStdout, defaultColor);

    fclose(fp);
    return 0;
}
