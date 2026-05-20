#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100000000

int linear_search(int arr[], int n, int x) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == x) {
            return i;
        }
    }
    return -1;
}

int binary_search(int arr[], int low, int high, int x) {
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] == x) {
            return mid;
        }
        if (arr[mid] < x) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

int main() {
    int* a = (int*) malloc(N * sizeof(int));
    clock_t s, e;
    int target = N - 1;

    for (int i = 0; i < N; i++) {
        a[i] = i;
    }

    printf("Array Size: %d\n\n", N);

    s = clock();
    linear_search(a, N, target);
    e = clock();
    printf("Linear Search Time: %f sec\n", (double) (e - s) / CLOCKS_PER_SEC);

    s = clock();
    binary_search(a, 0, N - 1, target);
    e = clock();
    printf("Binary Search Time: %f sec\n", (double) (e - s) / CLOCKS_PER_SEC);

    free(a);
    return 0;
}
