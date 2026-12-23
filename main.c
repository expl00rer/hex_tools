#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <ctype.h>

long check_size(FILE *f);
int hex_val(char a);
char *hex_text(FILE *f);
char *text_text(FILE *f);
int main(int argc, char **argv);

long check_size(FILE *f) {
    fseek(f, 0, SEEK_END);
    long result = ftell(f);
    if (result == 0) return 0;
    if (result < 0) return -1;
    rewind(f);
    return result;
}

int hex_val(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c -'a' + 10;
    else return -1;
}

char *hex_text(FILE *f) {
    long size = check_size(f);
    if (size <= 0) return NULL;

    unsigned char *buf = calloc((size_t)size + 1, 1);
    if (buf == NULL) return NULL;

    size_t n = fread(buf, 1, (size_t)size, f);
    if (n == 0 || n != (size_t)size) {
        free(buf);
        return NULL;
    }

    char *result = calloc((size_t)(size / 2) + 1, 1);
    if (result == NULL) {
        free(buf);
        return NULL;
    }

    int hi = -1;
    size_t j = 0;

    for (size_t i = 0; i < n; i++) {
        if (!isxdigit((unsigned char)buf[i])) continue;

        int val = hex_val((char)buf[i]);
        if (val < 0) {
            free(buf);
            free(result);
            return NULL;
        }

        if (hi == -1) {
            hi = val;
        } else {
            result[j++] = (char)((hi << 4) | val);
            hi = -1;
        }
    }

    if (hi != -1) {
        free(buf);
        free(result);
        return NULL;
    }

    free(buf);
    return result;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *f = fopen(argv[1], "rb");
    if (!f) {
        perror("fopen");
        return 1;
    }

    char *res = hex_text(f);
    fclose(f);

    if (!res) {
        printf("ERROR\n");
        return 1;
    }

    printf("%s\n", res);
    free(res);
    return 0;
}