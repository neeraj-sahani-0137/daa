#include <stdio.h>

int max(int a, int b) {
    return (a > b) ? a : b;
}

void solveKnapsack(int capacity, int weights[], int values[], int n) {
    int dpTable[n + 1][capacity + 1];

    for (int i = 0; i <= n; i++) {
        for (int w = 0; w <= capacity; w++) {
            if (i == 0 || w == 0) {
                dpTable[i][w] = 0;
            } else if (weights[i - 1] <= w) {
                dpTable[i][w] =
                    max(values[i - 1] + dpTable[i - 1][w - weights[i - 1]], dpTable[i - 1][w]);
            } else {
                dpTable[i][w] = dpTable[i - 1][w];
            }
        }
    }

    printf("Maximum value in Knapsack: %d\n", dpTable[n][capacity]);

    // Backtracking to find which items were included
    int res = dpTable[n][capacity];
    int w = capacity;
    printf("Items included (Weight): ");
    for (int i = n; i > 0 && res > 0; i--) {
        if (res != dpTable[i - 1][w]) {
            printf("%d ", weights[i - 1]);
            res -= values[i - 1];
            w -= weights[i - 1];
        }
    }
    printf("\n");
}

int main() {
    int values[] = {60, 100, 120};
    int weights[] = {10, 20, 30};
    int capacity = 50;
    int n = sizeof(values) / sizeof(values[0]);

    solveKnapsack(capacity, weights, values, n);

    return 0;
}
