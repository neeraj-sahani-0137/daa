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

void merge(int arr[], int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;
    int L[n1], R[n2];

    for (int i = 0; i < n1; i++) {
        L[i] = arr[l + i];
    }
    for (int j = 0; j < n2; j++) {
        R[j] = arr[m + 1 + j];
    }

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }
    while (i < n1) {
        arr[k++] = L[i++];
    }
    while (j < n2) {
        arr[k++] = R[j++];
    }
}

void merge_sort(int arr[], int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        merge_sort(arr, l, m);
        merge_sort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);
    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

void quick_sort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quick_sort(arr, low, pi - 1);
        quick_sort(arr, pi + 1, high);
    }
}

int main() {
    clock_t s, e;

    for (int i = 0; i < N; i++) {
        a[i] = rand() % N;
    }
    printf("Array Size: %d\n", N);

    s = clock();
    merge_sort(a, 0, N - 1);
    e = clock();
    printf("Merge Sort: %f sec\n", (double) (e - s) / CLOCKS_PER_SEC);

    for (int i = 0; i < N; i++) {
        a[i] = rand() % N;
    }
    s = clock();
    quick_sort(a, 0, N - 1);
    e = clock();
    printf("Quick Sort: %f sec\n", (double) (e - s) / CLOCKS_PER_SEC);

    return 0;
}
