#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

typedef union {
    uint64_t full;
    struct {
        uint32_t low;
        uint32_t high;
    } half;
} Number64;

typedef struct {
    uint64_t low;
    uint64_t high;
} Number128;

Number128 multiply64(uint64_t x, uint64_t y) {
    Number64 X, Y;
    X.full = x;
    Y.full = y;

    uint64_t p1 = (uint64_t)X.half.high * Y.half.high;
    uint64_t p2 = (uint64_t)X.half.low * Y.half.low;
    
    uint64_t sumX = (uint64_t)X.half.high + X.half.low;
    uint64_t sumY = (uint64_t)Y.half.high + Y.half.low;
    uint64_t p3 = sumX * sumY;

    uint64_t middle = p3 - p1 - p2;

    Number128 result;
    result.low = p2 + (middle << 32);
    uint64_t carry = (result.low < p2) ? 1 : 0;
    
    result.high = p1 + (middle >> 32) + carry;

    return result;
}

bool isZero(Number128 n) {
    return n.low == 0 && n.high == 0;
}

void printNumber128(Number128 n) {
    if (isZero(n)) {
        printf("0\n");
        return;
    }

    char buf[64];
    int pos = 0;

    while (!isZero(n)) {
        uint64_t rem = 0;
        uint64_t new_high = 0, new_low = 0;

        for (int i = 63; i >= 0; i--) {
            rem = (rem << 1) | ((n.high >> i) & 1);
            if (rem >= 10) {
                rem -= 10;
                new_high |= (1ULL << i);
            }
        }
        for (int i = 63; i >= 0; i--) {
            rem = (rem << 1) | ((n.low >> i) & 1);
            if (rem >= 10) {
                rem -= 10;
                new_low |= (1ULL << i);
            }
        }

        buf[pos++] = '0' + (char)rem;
        n.high = new_high;
        n.low  = new_low;
    }

    for (int i = pos - 1; i >= 0; i--) putchar(buf[i]);
    putchar('\n');
}

int main(int argc, char* argv[]) {
    uint64_t a = strtoull(argv[1], NULL, 10);
    uint64_t b = strtoull(argv[2], NULL, 10);

    Number128 result = multiply64(a, b);

    printNumber128(result);

    return 0;
}