/*
 * lcs_blank.c — fill in the LCS DP.
 *   Build: gcc -Wall -Wextra -std=c11 -o lcs_blank lcs_blank.c
 */
#include <stdio.h>
#include <string.h>

/* TODO: bottom-up Longest Common Subsequence length.
 * Recurrence:
 *   dp[i][j] = 0                              if i==0 or j==0
 *            = dp[i-1][j-1] + 1               if X[i-1] == Y[j-1]
 *            = max(dp[i-1][j], dp[i][j-1])    otherwise
 */
int lcs_len(const char *X, const char *Y) {
    (void)X; (void)Y;
    return 0;
}

int main(void) {
    printf("LCS(\"AGCAT\", \"GAC\") = %d   (expected 2)\n",
           lcs_len("AGCAT", "GAC"));
    printf("LCS(\"ABCBDAB\", \"BDCAB\") = %d   (expected 4)\n",
           lcs_len("ABCBDAB", "BDCAB"));
    return 0;
}
