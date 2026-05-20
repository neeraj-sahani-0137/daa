#include <stdio.h>
#include <string.h>

#define D 256 // Number of characters in the input alphabet

void searchRabinKarp(char pat[], char txt[], int q) {
    int m = strlen(pat);
    int n = strlen(txt);
    int i, j;
    int p = 0; // hash value for pattern
    int t = 0; // hash value for txt
    int h = 1;

    // The value of h would be "pow(D, m-1) % q"
    for (i = 0; i < m - 1; i++) {
        h = (h * D) % q;
    }

    // Calculate the initial hash value of pattern and first window of text
    for (i = 0; i < m; i++) {
        p = (D * p + pat[i]) % q;
        t = (D * t + txt[i]) % q;
    }

    // Slide the pattern over text one by one
    for (i = 0; i <= n - m; i++) {
        // Check hash values. If they match, check characters one by one
        if (p == t) {
            for (j = 0; j < m; j++) {
                if (txt[i + j] != pat[j]) {
                    break;
                }
            }
            if (j == m) {
                printf("Pattern found at index %d\n", i);
            }
        }

        // Calculate hash value for next window: Remove leading digit, add trailing digit
        if (i < n - m) {
            t = (D * (t - txt[i] * h) + txt[i + m]) % q;

            // We might get negative value of t, converting it to positive
            if (t < 0) {
                t = (t + q);
            }
        }
    }
}

int main() {
    char txt[] = "GEEKS FOR GEEKS";
    char pat[] = "GEEK";
    int q = 101; // A prime number

    searchRabinKarp(pat, txt, q);

    return 0;
}
