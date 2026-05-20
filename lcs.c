#include <stdio.h>
#include <string.h>

int max(int a, int b) {
    return (a > b) ? a : b;
}

void getLcs(char* s1, char* s2) {
    int m = strlen(s1);
    int n = strlen(s2);
    int dpTable[m + 1][n + 1];

    for (int i = 0; i <= m; i++) {
        for (int j = 0; j <= n; j++) {
            if (i == 0 || j == 0) {
                dpTable[i][j] = 0;
            } else if (s1[i - 1] == s2[j - 1]) {
                dpTable[i][j] = dpTable[i - 1][j - 1] + 1;
            } else {
                dpTable[i][j] = max(dpTable[i - 1][j], dpTable[i][j - 1]);
            }
        }
    }

    int index = dpTable[m][n];
    char lcsAlgo[index + 1];
    lcsAlgo[index] = '\0';

    int i = m, j = n;
    while (i > 0 && j > 0) {
        if (s1[i - 1] == s2[j - 1]) {
            lcsAlgo[index - 1] = s1[i - 1];
            i--;
            j--;
            index--;
        } else if (dpTable[i - 1][j] > dpTable[i][j - 1]) {
            i--;
        } else {
            j--;
        }
    }

    printf("LCS Length: %d\n", dpTable[m][n]);
    printf("LCS Sequence: %s\n", lcsAlgo);
}

int main() {
    char s1[] = "ABCBDAB";
    char s2[] = "BDCABA";

    getLcs(s1, s2);

    return 0;
}
