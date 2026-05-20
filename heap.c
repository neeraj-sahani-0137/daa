#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 50000

int a[N];

void swap(int* x, int* y) {
    int temp = *x;
    *x = *y;
    *y = temp;
}

void heapify(int arr[], int n, int i) {
    int largest = i;
    int l = 2 * i + 1;
    int r = 2 * i + 2;

    if (l < n && arr[l] > arr[largest]) {
        largest = l;
    }
    if (r < n && arr[r] > arr[largest]) {
        largest = r;
    }
    if (largest != i) {
        swap(&arr[i], &arr[largest]);
        heapify(arr, n, largest);
    }
}

void heap_sort(int arr[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(arr, n, i);
    }

    for (int i = n - 1; i > 0; i--) {
        swap(&arr[0], &arr[i]);
        heapify(arr, i, 0);
    }
}

int main() {
    clock_t s, e;

    // Heap Sort is O(N log N) in all cases
    for (int i = 0; i < N; i++) {
        a[i] = i;
    }
    printf("Array Size: %d (Ascending Order)\n\n", N);

    s = clock();
    heap_sort(a, N);
    e = clock();

    printf("Heap Sort: %f sec\n", (double) (e - s) / CLOCKS_PER_SEC);

    return 0;
}
