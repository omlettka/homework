#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "../includes/print.h"
#include "../includes/update.h"

int main(){
    int n, k;
    int** next;
    int** data;

    FILE *input = fopen("input.txt", "r");
    if (input == NULL) {
        return 1;
    }
    fscanf(input, "%d %d", &n, &k);
    fclose(input);


    data = malloc(n * sizeof(int*));
    next = malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++) {
        data[i] = calloc(n, sizeof(int));
        next[i] = calloc(n, sizeof(int));
    }

    srand(time(NULL));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            data[i][j] = rand() % 4 == 0;

                
    char filename[64];

    for (int i = 0; i < k; i++) {
        snprintf(filename, sizeof(filename), "output_%d.txt", i);
    
        FILE *f = fopen(filename, "w");
        if (f == NULL) {
            return 1;
        }
        print(f, n, data);
        update(n, next, data);
        int** tmp = data; data = next; next = tmp;
        fclose(f);
    }

    return 0;
}