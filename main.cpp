#include <stdio.h>
#include <stdlib.h>


static void print_(const int *Q, int K, long num)
{
    printf("%ld: ", num);
    for (int i = 0; i < K; i++) printf("%d ", Q[i]);
    printf("\n");
}

static int is_safe_matrix(char **board, int K, int r, int c)
{
    for (int i = 0; i < r; i++)
        if (board[i][c]) return 0;
    for (int i = r - 1, j = c - 1; i >= 0 && j >= 0; i--, j--)
        if (board[i][j]) return 0;
    for (int i = r - 1, j = c + 1; i >= 0 && j < K; i--, j++)
        if (board[i][j]) return 0;
    return 1;
}

static void place_matrix(char **board, int K, int r, long *count, int print)
{
    if (r == K) {
        (*count)++;
        if (print) {
            int *Q = (int *)malloc(K * sizeof(int));
            for (int i = 0; i < K; i++)
                for (int j = 0; j < K; j++)
                    if (board[i][j]) Q[i] = j + 1;
            print_(Q, K, *count);
            free(Q);
        }
        return;
    }
    for (int c = 0; c < K; c++)
        if (is_safe_matrix(board, K, r, c)) {
            board[r][c] = 1;
            place_matrix(board, K, r + 1, count, print);
            board[r][c] = 0;
        }
}

long solve_matrix(int K, int print)
{
    long count = 0;
    char **board = (char **)malloc(K * sizeof(char *));
    for (int i = 0; i < K; i++) board[i] = (char *)calloc(K, sizeof(char));
    place_matrix(board, K, 0, &count, print);
    for (int i = 0; i < K; i++) free(board[i]);
    free(board);
    return count;
}

int main()
{
    int k;
    int print = 1;

    printf("K = ");
    if (scanf("%d", &k) != 1) return 0;
    if (k < 1) { printf("K <= 1\n"); return 0; }

    printf("Sposob 1\n");
    long ch = solve_matrix(k, print);
    printf("Kolichestvo rasstanovok: %ld\n", ch);
    return 0;
}