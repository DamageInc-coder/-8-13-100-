//Доработать программу из лабораторной работы №12 так, чтобы список необязательных параметров (имена файлов) поступал и обрабатывался как входные аргументы командной строки.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <getopt.h>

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

int main(int argc, char *argv[]) {
    static struct option long_options[] = {
        {"output", required_argument, NULL, 'o'},
        {"file", required_argument, NULL, 'f'},
        {0, 0, 0, 0}
    };

    char *dest = "result.txt";
    char *best_file = NULL;
    int max_lines = -1;
    int opt;
    int option_index = 0;
    int found_any = 0;

    printf("--- File Statistics ---\n");

    while ((opt = getopt_long(argc, argv, "o:f:", long_options, &option_index)) != -1) {
        switch (opt) {
            case 'o':
                dest = optarg;
                break;
            case 'f': {
                found_any = 1;
                int lines = count_lines(optarg);
                if (lines == -1) {
                    printf("File: %-20s | Error: Cannot open file\n", optarg);
                } else {
                    printf("File: %-20s | Lines: %d\n", optarg, lines);
                    if (lines > max_lines) {
                        max_lines = lines;
                        best_file = optarg;
                    }
                }
                break;
            }
            default:
                fprintf(stderr, "Usage: %s [-o output] -f file1 -f file2 ...\n", argv[0]);
                system("pause");
                return 1;
        }
    }
    printf("-----------------------\n");

    if (!found_any || best_file == NULL) {
        printf("No valid input files provided.\n");
        system("pause");
        return 1;
    }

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

    printf("\nOpening %s in Notepad...\n", dest);
    char command[256];
    snprintf(command, sizeof(command), "notepad %s", dest);
    system(command);

    return 0;
}
