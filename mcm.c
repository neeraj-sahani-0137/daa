#include <limits.h>
#include <stdio.h>

void printParens(int n, int s[n][n], int i, int j) {
    if (i == j) {
        printf("A%d", i);
    } else {
        printf("(");
        printParens(n, s, i, s[i][j]);
        printParens(n, s, s[i][j] + 1, j);
        printf(")");
    }
}

void solveMcm(int p[], int n) {
    int m[n][n]; // cost table
    int s[n][n]; // split point table

    // Cost is 0 when multiplying one matrix
    for (int i = 1; i < n; i++) {
        m[i][i] = 0;
    }

    // len is the chain length
    for (int len = 2; len < n; len++) {
        for (int i = 1; i < n - len + 1; i++) {
            int j = i + len - 1;
            m[i][j] = INT_MAX;

            for (int k = i; k <= j - 1; k++) {
                int cost = m[i][k] + m[k + 1][j] + (p[i - 1] * p[k] * p[j]);
                if (cost < m[i][j]) {
                    m[i][j] = cost;
                    s[i][j] = k;
                }
            }
        }
    }

    printf("Min Multiplications: %d\n", m[1][n - 1]);
    printf("Optimal Parenthesization: ");
    printParens(n, s, 1, n - 1);
    printf("\n");
}

int main() {
    // Dimensions of matrices: A1(10x30), A2(30x5), A3(5x60)
    int p[] = {10, 30, 5, 60};
    int n = sizeof(p) / sizeof(p[0]);

    solveMcm(p, n);

    return 0;
}
