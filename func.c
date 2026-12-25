#include "func.h"

#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <ctype.h>
#include <string.h>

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
    result[size / 2] = '\0';
    return result;
}

char *text_hex(FILE *f) {
    //1. приняла текст 2.выделила память на буфер 3.провери на валидность 4.провила сдвиги //
    //размер текст - два хекс //
    long size = check_size(f);
    if (size == 0 || size == -1) return NULL;

    char *buf = calloc(size, 1);
    if (buf == NULL) return NULL;

    long n = fread(buf, 1, size, f);
    if (n != size) {free(buf); return NULL;}

    //взял текст. проверил на вшивость. извлек букву. сдвинул. поставил.
    char *result = calloc(size * 2 + 1, 1);
    if (result == NULL) {free(buf); return NULL;}

    static const char hex_digits[] = "0123456789abcdef";
    for (long i = 0, j = 0; i < size; i++, j+=2) {
        unsigned char letter = (unsigned char)buf[i];
        result[j] = hex_digits[letter >> 4];
        result[j + 1] = hex_digits[letter & 0xF];
    }
    free(buf);
    result[size * 2] = '\0';
    return result;
}