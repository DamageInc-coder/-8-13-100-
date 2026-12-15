// Создать список интерфейсов функций, определённых в файле с программой на языке Си
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE 1024

int is_keyword(const char *word) {
    const char *keywords[] = {
        "if", "while", "for", "switch", "return", "sizeof",
        "else", "do", "case", "break", "continue", "goto", NULL
    };
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(word, keywords[i]) == 0) return 1;
    }
    return 0;
}

void trim(char *str) {
    char *start = str;
    while (isspace((unsigned char)*start)) start++;
    char *end = start + strlen(start) - 1;
    while (end >= start && isspace((unsigned char)*end)) {
        *end = '\0';
        end--;
    }
    if (start != str) memmove(str, start, strlen(start) + 1);
}

int main(void) {
    FILE *fin = fopen("input.c", "r");
    if (fin == NULL) {
        printf("Error: Cannot open input.c\n");
        system("pause");
        return 1;
    }

    FILE *fout = fopen("output.txt", "w");
    if (fout == NULL) {
        printf("Error: Cannot open output.txt\n");
        fclose(fin);
        system("pause");
        return 1;
    }

    char line[MAX_LINE];
    char prev_line[MAX_LINE] = {0};
    int found_any = 0;

    while (fgets(line, MAX_LINE, fin) != NULL) {
        char *brace = strchr(line, '{');

        if (brace != NULL) {
            char combined[MAX_LINE * 2];
            strcpy(combined, prev_line);
            strncat(combined, line, brace - line);

            char *open_paren = strchr(combined, '(');
            char *close_paren = strrchr(combined, ')');

            if (open_paren != NULL && close_paren != NULL && open_paren < close_paren) {
                char *ptr = open_paren - 1;
                while (ptr >= combined && isspace((unsigned char)*ptr)) ptr--;

                char *name_end = ptr + 1;
                while (ptr >= combined && (isalnum((unsigned char)*ptr) || *ptr == '_')) ptr--;
                char *name_start = ptr + 1;

                int len = name_end - name_start;
                if (len > 0 && len < 255) {
                    char func_name[256] = {0};
                    strncpy(func_name, name_start, len);
                    func_name[len] = '\0';

                    if (!is_keyword(func_name) && strcmp(func_name, "main") != 0) {
                        char *ret_start = name_start;
                        while (ret_start > combined && *(ret_start - 1) != '\n' && *(ret_start - 1) != ';' && *(ret_start - 1) != '}' && *(ret_start - 1) != '#') {
                            ret_start--;
                        }

                        char interface[MAX_LINE * 2] = {0};
                        int int_len = (close_paren - ret_start) + 1;
                        strncpy(interface, ret_start, int_len);
                        interface[int_len] = '\0';

                        trim(interface);
                        if (strlen(interface) > 0 && interface[0] != '#') {
                            fprintf(fout, "%s;\n", interface);
                            found_any = 1;
                        }
                    }
                }
            }
        }
        strcpy(prev_line, line);
    }

    fclose(fin);
    fclose(fout);

    if (!found_any) {
        printf("No functions found.\n");
    } else {
        printf("Opening output.txt...\n");
    }

    system("notepad output.txt");
    return 0;
}
