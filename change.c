#include <limits.h>
#include <stdio.h>

void printCoins(int used[], int amt) {
    printf("Coins used: ");
    while (amt > 0) {
        printf("%d ", used[amt]);
        amt -= used[amt];
    }
    printf("\n");
}

void getChange(int c[], int n, int amt) {
    int dp[amt + 1];
    int used[amt + 1];

    dp[0] = 0;
    for (int i = 1; i <= amt; i++) {
        dp[i] = INT_MAX;
        used[i] = -1;
    }

    for (int i = 1; i <= amt; i++) {
        for (int j = 0; j < n; j++) {
            if (c[j] <= i) {
                int subRes = dp[i - c[j]];
                if (subRes != INT_MAX && subRes + 1 < dp[i]) {
                    dp[i] = subRes + 1;
                    used[i] = c[j];
                }
            }
        }
    }

    if (dp[amt] == INT_MAX) {
        printf("No solution for %d\n", amt);
    } else {
        printf("Min coins: %d\n", dp[amt]);
        printCoins(used, amt);
    }
}

int main() {
    int c[] = {1, 4, 6};
    // int c[] = {1, 2, 5, 10, 20};
    int n = sizeof(c) / sizeof(c[0]);
    int amt = 19;

    getChange(c, n, amt);

    return 0;
}
