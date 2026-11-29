#include <stdio.h>
#include <stdlib.h>
#include <time.h>
int** data;
int** next;
int n;


void update(){
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int cnt = 0;
            for (int di = -1; di <= 1; di++) {
                for (int dj = -1; dj <= 1; dj++) {
                    if (di == 0 && dj == 0) continue;
                    int ni = (i + di + n) % n;
                    int nj = (j + dj + n) % n;
                    cnt += data[ni][nj];
                }
            }
            if (data[i][j]) next[i][j] = (cnt == 2 || cnt == 3);
            else            next[i][j] = (cnt == 3);
        }
    }
};

void print(FILE *f){
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            fprintf(f, data[i][j] ? "# " : ". ");
        }
        fprintf(f, "\n");
    }
    fprintf(f, "\n");
};

int main(int argc, char* argv[]){
    n = atoi(argv[1]);
    int frameDelay = (argc > 2) ? atoi(argv[2]) : 100;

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

    FILE *f = fopen("output.txt", "w");
    if (f == NULL) {
        return 1;
    }
    fprintf(f, "\033[2J");

    for(int i = 0; i < 10; i++) {
        print(f);
        update();
        int** tmp = data; data = next; next = tmp;
    }

    fclose(f);
    return 0;
}