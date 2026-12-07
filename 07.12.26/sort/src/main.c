#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int IntCompare(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y);
}

static void SwapBytes(void *a, void *b, size_t elementSize) {
    char *pa = (char *)a;
    char *pb = (char *)b;
    while (elementSize--) {
        char tmp = *pa;
        *pa++ = *pb;
        *pb++ = tmp;
    }
}

static void QuickSortRec(void *base, long low, long high,
                         size_t elementSize,
                         int (*compare)(const void *, const void *),
                         void *pivotBuffer) {
    char *bytes = (char *)base;
    while (low < high) {
        long middle = low + (high - low) / 2;
        void *ptrLow    = bytes + low    * elementSize;
        void *ptrMiddle = bytes + middle * elementSize;
        void *ptrHigh   = bytes + high   * elementSize;

        if (compare(ptrLow, ptrMiddle) > 0) SwapBytes(ptrLow, ptrMiddle, elementSize);
        if (compare(ptrLow, ptrHigh)   > 0) SwapBytes(ptrLow, ptrHigh,   elementSize);
        if (compare(ptrMiddle, ptrHigh)> 0) SwapBytes(ptrMiddle, ptrHigh, elementSize);

        memcpy(pivotBuffer, ptrMiddle, elementSize);

        long left  = low;
        long right = high;
        while (left <= right) {
            while (compare(bytes + left  * elementSize, pivotBuffer) < 0) left++;
            while (compare(bytes + right * elementSize, pivotBuffer) > 0) right--;
            if (left <= right) {
                SwapBytes(bytes + left * elementSize, bytes + right * elementSize, elementSize);
                left++;
                right--;
            }
        }

        /* рекурсивно обрабатываем меньшую половину, большую — циклом */
        if (right - low < high - left) {
            QuickSortRec(base, low, right, elementSize, compare, pivotBuffer);
            low = left;
        } else {
            QuickSortRec(base, left, high, elementSize, compare, pivotBuffer);
            high = right;
        }
    }
}

void MyQuickSort(void *base, size_t elementCount, size_t elementSize,
                 int (*compare)(const void *, const void *)) {
    if (elementCount < 2) return;
    void *pivotBuffer = malloc(elementSize);
    if (!pivotBuffer) return;
    QuickSortRec(base, 0, (long)elementCount - 1, elementSize, compare, pivotBuffer);
    free(pivotBuffer);
}

/* ---------- Бинарный поиск ---------- */
void *MyBinarySearch(const void *key, const void *base,
                     size_t elementCount, size_t elementSize,
                     int (*compare)(const void *, const void *)) {
    const char *bytes = (const char *)base;
    long low  = 0;
    long high = (long)elementCount - 1;
    while (low <= high) {
        long middle = low + (high - low) / 2;
        int result = compare(key, bytes + middle * elementSize);
        if (result == 0) return (void *)(bytes + middle * elementSize);
        if (result < 0) high = middle - 1;
        else            low  = middle + 1;
    }
    return NULL;
}

/* ---------- Линейный поиск ---------- */
long LinearSearch(const int *array, long elementCount, int key) {
    for (long i = 0; i < elementCount; i++)
        if (array[i] == key) return i;
    return -1;
}

/* ---------- main ---------- */
int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "usage: %s N K M\n", argv[0]);
        return 1;
    }

    long elementCount = atol(argv[1]);
    long repetitions  = atol(argv[2]);
    int  maxValue     = atoi(argv[3]);

    if (elementCount <= 0 || repetitions <= 0 || maxValue < 0) {
        fprintf(stderr, "bad arguments\n");
        return 1;
    }

    int *array = malloc(elementCount * sizeof(int));
    if (!array) { perror("malloc"); return 1; }

    srand((unsigned)time(NULL));
    for (long i = 0; i < elementCount; i++)
        array[i] = rand() % (maxValue + 1);

    printf("N=%ld, K=%ld, M=%d\n", elementCount, repetitions, maxValue);

    /* a) линейный поиск */
    volatile long hitCount = 0;
    clock_t startTime = clock();
    for (long i = 0; i < repetitions; i++) {
        int key = rand() % (maxValue + 1);
        if (LinearSearch(array, elementCount, key) >= 0) hitCount++;
    }
    clock_t endTime = clock();
    printf("a) Linear search x%ld:   %.6f s (hits=%ld)\n",
           repetitions,
           (double)(endTime - startTime) / CLOCKS_PER_SEC,
           hitCount);

    /* b) быстрая сортировка */
    startTime = clock();
    MyQuickSort(array, elementCount, sizeof(int), IntCompare);
    endTime = clock();
    printf("b) Quicksort:            %.6f s\n",
           (double)(endTime - startTime) / CLOCKS_PER_SEC);

    /* c) бинарный поиск */
    hitCount = 0;
    startTime = clock();
    for (long i = 0; i < repetitions; i++) {
        int key = rand() % (maxValue + 1);
        if (MyBinarySearch(&key, array, elementCount, sizeof(int), IntCompare) != NULL)
            hitCount++;
    }
    endTime = clock();
    printf("c) Binary search x%ld:   %.6f s (hits=%ld)\n",
           repetitions,
           (double)(endTime - startTime) / CLOCKS_PER_SEC,
           hitCount);

    free(array);
    return 0;
}