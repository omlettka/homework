#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <signal.h>

int** data;
int** next;
int n;

// при Ctrl+C возвращаем курсор, иначе он останется скрытым
void onExit(int sig){
    (void)sig;
    printf("\033[?25h\n");
    exit(0);
}

// один шаг: считаем соседей (поле замкнуто в тор), результат пишем в next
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

void print(){
    printf("\033[H"); // курсор в начало: новый кадр пишется поверх старого, без очистки
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            fputs(data[i][j] ? "# " : ". ", stdout);
        }
        putchar('\n');
    }
    fflush(stdout);
};

int main(int argc, char* argv[]){
    if (argc < 2) {
        fprintf(stderr, "Использование: %s <размер> [задержка_мс]\n", argv[0]);
        return 1;
    }
    n = atoi(argv[1]);
    if (n <= 0) {
        fprintf(stderr, "Размер должен быть положительным числом\n");
        return 1;
    }
    int frameDelay = (argc > 2) ? atoi(argv[2]) : 100; // мс между кадрами

    data = malloc(n * sizeof(int*));
    next = malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++) {
        data[i] = calloc(n, sizeof(int));
        next[i] = calloc(n, sizeof(int));
    }

    srand(time(NULL));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            data[i][j] = rand() % 4 == 0; // ~25% живых клеток

    signal(SIGINT, onExit);
    printf("\033[2J\033[?25l"); // один раз очищаем экран и прячем курсор

    while (1) {
        print();
        update();
        int** tmp = data; data = next; next = tmp; // swap
        usleep(frameDelay * 1000);
    }

    return 0;
}