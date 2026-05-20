#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 500000
#define MAX 100000

typedef struct Node {
    float val;
    struct Node* next;
} Node;

int get_max(int arr[], int n) {
    int m = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > m) {
            m = arr[i];
        }
    }
    return m;
}

void counting(int arr[], int n) {
    int k = get_max(arr, n);
    int* cnt = (int*) calloc(k + 1, sizeof(int));
    int* out = (int*) malloc(n * sizeof(int));

    for (int i = 0; i < n; i++) {
        cnt[arr[i]]++;
    }

    for (int i = 1; i <= k; i++) {
        cnt[i] += cnt[i - 1];
    }
    for (int i = n - 1; i >= 0; i--) {
        out[cnt[arr[i]] - 1] = arr[i];
        cnt[arr[i]]--;
    }
    for (int i = 0; i < n; i++) {
        arr[i] = out[i];
    }

    free(cnt);
    free(out);
}

void bucket(float arr[], int n) {
    Node** heads = (Node**) calloc(n, sizeof(Node*));

    for (int i = 0; i < n; i++) {
        int idx = (int) (n * arr[i]);
        Node* new_n = (Node*) malloc(sizeof(Node));
        new_n->val = arr[i];

        // Sorted insertion into bucket
        if (!heads[idx] || heads[idx]->val >= arr[i]) {
            new_n->next = heads[idx];
            heads[idx] = new_n;
        } else {
            Node* curr = heads[idx];
            while (curr->next && curr->next->val < arr[i]) {
                curr = curr->next;
            }
            new_n->next = curr->next;
            curr->next = new_n;
        }
    }

    int k = 0;
    for (int i = 0; i < n; i++) {
        Node* curr = heads[i];
        while (curr) {
            arr[k++] = curr->val;
            Node* tmp = curr;
            curr = curr->next;
            free(tmp); // Clean up as we go
        }
    }
    free(heads);
}

void radix_pass(int arr[], int n, int exp) {
    int cnt[10] = {0}, *out = (int*) malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        cnt[(arr[i] / exp) % 10]++;
    }
    for (int i = 1; i < 10; i++) {
        cnt[i] += cnt[i - 1];
    }
    for (int i = n - 1; i >= 0; i--) {
        out[cnt[(arr[i] / exp) % 10] - 1] = arr[i];
        cnt[(arr[i] / exp) % 10]--;
    }
    for (int i = 0; i < n; i++) {
        arr[i] = out[i];
    }
    free(out);
}
void radix(int arr[], int n) {
    int m = get_max(arr, n);
    for (int exp = 1; m / exp > 0; exp *= 10) {
        radix_pass(arr, n, exp);
    }
}

int main() {
    clock_t s, e;
    int* a = malloc(N * sizeof(int));
    int* c = malloc(N * sizeof(int));
    float* b = malloc(N * sizeof(float));
    srand(time(NULL));

    for (int i = 0; i < N; i++) {
        a[i] = c[i] = rand() % MAX;
        b[i] = (float) rand() / (RAND_MAX + 1.0);
    }

    printf("Array Size: %d (Random Order)\n\n", N);

    s = clock();
    counting(a, N);
    e = clock();
    printf("Counting : %f sec\n", (double) (e - s) / CLOCKS_PER_SEC);

    s = clock();
    bucket(b, N);
    e = clock();
    printf("Bucket   : %f sec\n", (double) (e - s) / CLOCKS_PER_SEC);

    s = clock();
    radix(c, N);
    e = clock();
    printf("Radix    : %f sec\n", (double) (e - s) / CLOCKS_PER_SEC);

    free(a);
    free(b);
    free(c);

    return 0;
}
