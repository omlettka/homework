#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void xor(const char *filename, const char *key) {
    FILE *f = fopen(filename, "rb");
    if (f == NULL) {
        exit(-1);
    }
    
    FILE *tmp = fopen("temp.tmp", "wb");
    if (tmp == NULL) {
        fclose(f);
        exit(-1);
    }

    int key_len = strlen(key);
    int c = fgetc(f);
    int i = 0;

    
    while (c != EOF) {
        fputc(c ^ key[i % key_len], tmp);
        i++;
        c = fgetc(f);
    }

    fclose(f);
    fclose(tmp);

    remove(filename);
    rename("temp.tmp", filename);
}