#ifndef FUNC_H
#define FUNC_H

#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include <ctype.h>
#include <string.h>

long check_size(FILE *f);
int hex_val(char a);
char *hex_text(FILE *f);
char *text_hex(FILE *f);

unsigned char* elf_load_file(const char *path);
uint16_t read_u16(const unsigned char *buf, size_t off);
uint32_t read_u32(const unsigned char *buf, size_t off);
uint64_t read_u64(const unsigned char *buf, size_t off);
int parse_elf_header(const unsigned char *hdr, size_t len);
void print_elf_header(const unsigned char *hdr);

#endif