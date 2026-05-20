#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10000

int a[N], b[N], c[N];

void swap(int* x, int* y) {
    int temp = *x;
    *x = *y;
    *y = temp;
}

void bubble(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int is_swapped = 0;
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
                is_swapped = 1;
            }
        }
        if (!is_swapped) {
            break;
        }
    }
}

void selection(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[min]) {
                min = j;
            }
        }
        swap(&arr[i], &arr[min]);
    }
}

void insertion(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i], j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

int main() {
    clock_t stt, end;

    for (int i = 0; i < N; i++) {
        a[i] = b[i] = c[i] = N - i;
    }

    printf("Array Size: %d (Reverse Order)\n\n", N);

    stt = clock();
    bubble(a, N);
    end = clock();
    printf("Bubble Sort    : %f sec\n", (double) (end - stt) / CLOCKS_PER_SEC);

    stt = clock();
    selection(b, N);
    end = clock();
    printf("Selection Sort : %f sec\n", (double) (end - stt) / CLOCKS_PER_SEC);

    stt = clock();
    insertion(c, N);
    end = clock();
    printf("Insertion Sort : %f sec\n", (double) (end - stt) / CLOCKS_PER_SEC);

    return 0;
}
