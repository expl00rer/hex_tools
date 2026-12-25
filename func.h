#ifndef FUNC_H
#define FUNC_H

#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <ctype.h>
#include <string.h>

long check_size(FILE *f);
int hex_val(char a);
char *hex_text(FILE *f);
char *text_hex(FILE *f);

#endif