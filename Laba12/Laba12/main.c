//Из группы файлов выбрать и скопировать файл с наибольшим количеством строк. Имена файлов передаются в списке необязательных параметров.


#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>

int count_lines(const char *filename) {
    FILE *fp = fopen(filename, "rt");
    if (fp == NULL) return -1;

    int lines = 0, ch, last_was_newline = 1;
    while ((ch = fgetc(fp)) != EOF) {
        if (ch == '\n') {
            lines++;
            last_was_newline = 1;
        } else {
            last_was_newline = 0;
        }
    }
    if (!last_was_newline) lines++;
    fclose(fp);
    return lines;
}

void copy_file(const char *src, const char *dst) {
    FILE *in = fopen(src, "rt");
    FILE *out = fopen(dst, "wt");
    if (in == NULL || out == NULL) {
        if (in) fclose(in);
        if (out) fclose(out);
        return;
    }

    int ch;
    while ((ch = fgetc(in)) != EOF) fputc(ch, out);
    fclose(in);
    fclose(out);
}

void find_and_copy_max(int count, const char *dest, ...) {
    va_list ptr;
    va_start(ptr, dest);

    const char *best_file = NULL;
    int max_lines = -1;

    printf("--- File Statistics ---\n");
    for (int i = 0; i < count; i++) {
        const char *fname = va_arg(ptr, const char *);
        int lines = count_lines(fname);

        if (lines == -1) {
            printf("File: %-15s | Error: Cannot open file\n", fname);
        } else {
            printf("File: %-15s | Lines: %d\n", fname, lines);
            if (lines > max_lines) {
                max_lines = lines;
                best_file = fname;
            }
        }
    }
    va_end(ptr);

    printf("-----------------------\n");

    if (best_file != NULL) {
        printf("Best file: %s (%d lines)\n", best_file, max_lines);
        copy_file(best_file, dest);
        printf("Copied to %s\n\n", dest);

        printf("--- Contents of %s ---\n", dest);
        FILE *show = fopen(dest, "rt");
        if (show != NULL) {
            char c;
            while ((c = fgetc(show)) != EOF) {
                putchar(c);
            }
            fclose(show);
        }
        printf("\n-------------------------\n");
    } else {
        printf("No valid files found.\n");
    }
}

int main(void) {
    find_and_copy_max(3, "result.txt", "file1.txt", "file2.txt", "file3.txt");

    printf("\nOpening result.txt in Notepad...\n");
    system("notepad result.txt");

    return 0;
}
