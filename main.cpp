#include <stdio.h>
#include <stdlib.h>

void print_(const int *Q, int k, long num)
{
    printf("%ld: ", num);
    for (int i = 0; i < k; i++) printf("%d ", Q[i]);
    printf("\n");
}

void Queen(int stolb, int k, int *strok, int *rd, int *ld, int *Q, long *ch, int print)
{
    for (int i = 1; i <= k; i++)
        if (strok[i] == 0 && rd[stolb - i + k] == 0 && ld[stolb + i] == 0) {
            strok[i] = 1; rd[stolb - i + k] = 1; ld[stolb + i] = 1; Q[stolb] = i;
            if (stolb == k) {
                (*ch)++;
                if (print) print_(Q + 1, k, *ch);
            } else
                Queen(stolb + 1, k, strok, rd, ld, Q, ch, print);
            strok[i] = 0; rd[stolb - i + k] = 0; ld[stolb + i] = 0;
        }
}

long solve(int k, int print)
{
    long ch = 0;
    int *strok = (int *)calloc(k + 2,     sizeof(int));
    int *rd = (int *)calloc(2 * k + 2, sizeof(int));
    int *ld = (int *)calloc(2 * k + 2, sizeof(int));
    int *Q = (int *)calloc(k + 2,     sizeof(int));
    Queen(1, k, strok, rd, ld, Q, &ch, print);
    free(strok); free(rd); free(ld); free(Q);
    return ch;
}

int main(void)
{
    int k;
    int print = 1;

    printf("K = ");
    if (scanf("%d", &k) != 1) return 0;
    if (k < 1) { printf("K <= 1\n"); return 0; }

    printf("Sposob 2\n");
    long c2 = solve(k, print);
    printf("Kolichestvo rasstanovok: %ld\n", c2);
    return 0;
}