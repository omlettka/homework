#include <stdio.h>
void print(FILE *f, int n, int** data){
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            fprintf(f, data[i][j] ? "# " : ". ");
        }
        fprintf(f, "\n");
    }
    fprintf(f, "\n");
};