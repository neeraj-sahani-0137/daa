#include <stdio.h>

typedef unsigned long long u64;

u64 fact_rec(int n) {
    if (n <= 1) {
        return 1;
    }
    return n * fact_rec(n - 1);
}

u64 fact_iter(int n) {
    u64 res = 1;
    for (int i = 2; i <= n; i++) {
        res *= i;
    }
    return res;
}

int main() {
    int n, opt;

    printf("Enter a non-negative integer: ");

    if (scanf("%d", &n) != 1 || n < 0) {
        printf("Error: Invalid input.\n");
        return 1;
    }

    printf("\n[1] Recursion\n[2] Iteration\nChoice: ");
    scanf("%d", &opt);
    u64 res = 0;

    if (opt == 1) {
        res = fact_rec(n);
    }

    else if (opt == 2) {
        res = fact_iter(n);
    } else {
        printf("Error: Invalid selection.\n");
        return 1;
    }

    printf("\nFactorial of %d is: %llu\n", n, res);
    return 0;
}
