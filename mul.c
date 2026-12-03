/*
 * mul.c - Matrix multiply C = A * B
 *
 * Each multiply function must have a prototype of the form:
 * void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);
 *
 * A multiply function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */
#include <stdio.h>
#include "cachelab.h"

int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);

/*
 * mul_submit - This is the solution multiply function that you will be
 *     graded on for Part C of the assignment. Do not change the
 *     description string "Multiply submission", as the driver searches
 *     for that string to identify the multiply function to be graded.
 *     C starts out holding garbage, so every element of C must be written.
 */
char mul_submit_desc[] = "Multiply submission";

void mul_submit(int M, int N, int A[N][M],
                int B[M][N], int C[N][N])
{
    int i, j, k, a;
    int c00, c01, c02, c03;
    int c10, c11, c12, c13;
    int c20, c21, c22, c23;

    if (M == 32 && N == 32) {
        /* 3x4 register blocking */
        for (i = 0; i < N; i += 3) {
            for (j = 0; j < N; j += 4) {
                c00 = c01 = c02 = c03 = 0;
                c10 = c11 = c12 = c13 = 0;
                c20 = c21 = c22 = c23 = 0;

                /* Alternate traversal direction */
                for (k = ((j / 4) & 1) ? M - 1 : 0;
                     ((j / 4) & 1) ? k >= 0 : k < M;
                     k += ((j / 4) & 1) ? -1 : 1) {

                    a = A[i][k];
                    c00 += a * B[k][j];
                    c01 += a * B[k][j + 1];
                    c02 += a * B[k][j + 2];
                    c03 += a * B[k][j + 3];

                    if (i + 1 < N) {
                        a = A[i + 1][k];
                        c10 += a * B[k][j];
                        c11 += a * B[k][j + 1];
                        c12 += a * B[k][j + 2];
                        c13 += a * B[k][j + 3];
                    }

                    if (i + 2 < N) {
                        a = A[i + 2][k];
                        c20 += a * B[k][j];
                        c21 += a * B[k][j + 1];
                        c22 += a * B[k][j + 2];
                        c23 += a * B[k][j + 3];
                    }
                }

                /* Write results after accumulation */
                C[i][j] = c00;
                C[i][j + 1] = c01;
                C[i][j + 2] = c02;
                C[i][j + 3] = c03;

                if (i + 1 < N) {
                    C[i + 1][j] = c10;
                    C[i + 1][j + 1] = c11;
                    C[i + 1][j + 2] = c12;
                    C[i + 1][j + 3] = c13;
                }

                if (i + 2 < N) {
                    C[i + 2][j] = c20;
                    C[i + 2][j + 1] = c21;
                    C[i + 2][j + 2] = c22;
                    C[i + 2][j + 3] = c23;
                }
            }
        }
    } else {
        /* General matrix multiplication */
        for (i = 0; i < N; i++) {
            for (j = 0; j < N; j++) {
                a = 0;
                for (k = 0; k < M; k++) {
                    a += A[i][k] * B[k][j];
                }
                C[i][j] = a;
            }
        }
    }
}


/*
 * mul - A simple baseline multiply function, not optimized for the cache.
 */
char mul_desc[] = "Simple i-j-k multiply";
void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            tmp = 0;
            for (k = 0; k < M; k++)
                tmp += A[i][k] * B[k][j];
            C[i][j] = tmp;
        }
    }
}

/*
 * registerFunctions - This function registers your multiply functions
 *     with the driver. At runtime, the driver will evaluate each of the
 *     registered functions and summarize their performance. This is a
 *     handy way to experiment with different multiply strategies.
 */
void registerFunctions()
{
    /* Register your solution function */
    registerMulFunction(mul_submit, mul_submit_desc);

    /* Register any additional multiply functions */
    registerMulFunction(mul, mul_desc);
}

/*
 * is_mul - This helper function checks if C is the product of A and B.
 *     You can check the correctness of your multiply by calling it
 *     before returning from the multiply function.
 */
int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, num;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            num = 0;
            for (k = 0; k < M; k++)
                num += A[i][k] * B[k][j];
            if (num != C[i][j])
                return 0;
        }
    }
    return 1;
}
