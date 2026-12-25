#include "func.h"

//переписать маин под выбор//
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

    printf("1. hex_text\n2. text_hex\n");
    int choice = 0;
    int n = scanf("%d", &choice);
    if (n == 0 || n == EOF) return 0;

    if (choice == 1) {
        unsigned char *res = (unsigned char*)hex_text(f);
        if (res == NULL) return -1;
        printf("%s\n", res);
        free(res);
        fclose(f);
        return 0;
    }
        
    if (choice == 2) {
        unsigned char *res = (unsigned char*)text_hex(f);
        if (res == NULL) return -1;

        for (size_t i = 0; res[i] != '\0' && res[i + 1] != '\0'; i+=2) {
            printf("%c", res[i]);
            printf("%c ", res[i+1]);
        }

        printf("\n");
        free(res);
        fclose(f);
        return 0;

    } else {
        printf("Bad input\n");
        fclose(f);
        return 1;
    }
}