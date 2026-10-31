#include <stdio.h>
#include <math.h>
#include <float.h>


static double f(unsigned long long n)
{
    long double x = (long double)n;
    return (double)expl(x * log1pl(1.0L / x));
}

int main(void)
{
    const char *line = "+-------------------+---------------------+---------------------+------------+";

    printf("%s\n", line);
    printf("| %-17s | %-19s | %-19s | %-10s |\n", "n", "(1+1/n)^n", "e", "delta");
    printf("%s\n", line);

    unsigned long long n = 1;
    for (;;) {
        double val   = f(n);
        double delta = M_E - val;

        printf("| %17llu | %19.15f | %19.15f | %10.3e |\n", n, val, M_E, delta);

        if (fabs(delta) < DBL_EPSILON)   /* достигли точности DBL_EPSILON */
            break;

        /* последовательность n: 1, 50, 100, 1000, 10000, ... */
        if (n == 1)       n = 50;
        else if (n == 50) n = 100;
        else              n *= 10;
    }

    printf("%s\n", line);
    return 0;
}