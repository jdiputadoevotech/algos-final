/*
 * lcs.c — Longest Common Subsequence via bottom-up DP.
 * Demo uses X = "AGCAT", Y = "GAC" (matches Trace 3 in 03-traces.md).
 *
 * Build: gcc -Wall -Wextra -std=c11 -o lcs lcs.c
 */
#include <stdio.h>
#include <string.h>

static int max_i(int a, int b) {
    if (a > b) {
        return a;
    }
    return b;
}

int lcs(const char *X, const char *Y, char *out, int out_cap) {
    int m = (int)strlen(X);
    int n = (int)strlen(Y);
    int dp[m + 1][n + 1];

    /* Fill the DP table. */
    for (int i = 0; i <= m; i++) {
        for (int j = 0; j <= n; j++) {
            if (i == 0 || j == 0) {
                dp[i][j] = 0;
            } else if (X[i - 1] == Y[j - 1]) {
                /* Characters match — extend the diagonal subsequence. */
                dp[i][j] = dp[i - 1][j - 1] + 1;
            } else {
                /* No match — take the best of "skip X[i]" or "skip Y[j]". */
                dp[i][j] = max_i(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }

    /* Print the table. */
    printf("        ");
    for (int j = 0; j < n; j++) {
        printf(" %c ", Y[j]);
    }
    printf("\n");

    for (int i = 0; i <= m; i++) {
        if (i == 0) {
            printf("     ");
        } else {
            printf("  %c  ", X[i - 1]);
        }
        for (int j = 0; j <= n; j++) {
            printf("%2d ", dp[i][j]);
        }
        printf("\n");
    }

    /* Reconstruct one LCS by walking the table backwards. */
    int len = dp[m][n];
    if (len + 1 > out_cap) {
        len = out_cap - 1;
    }
    int idx = dp[m][n];
    out[idx] = '\0';

    int i = m;
    int j = n;
    while (i > 0 && j > 0) {
        if (X[i - 1] == Y[j - 1]) {
            /* This character is part of the LCS — record and step diagonally. */
            out[--idx] = X[i - 1];
            i--;
            j--;
        } else if (dp[i - 1][j] >= dp[i][j - 1]) {
            i--;
        } else {
            j--;
        }
    }
    return dp[m][n];
}

int main(void) {
    const char *X = "AGCAT";
    const char *Y = "GAC";
    char out[64];

    printf("=== LCS of \"%s\" and \"%s\" ===\n", X, Y);
    int len = lcs(X, Y, out, sizeof(out));
    printf("\nLCS length = %d   (expected 2)\n", len);
    printf("One LCS    = \"%s\"\n", out);
    return 0;
}
