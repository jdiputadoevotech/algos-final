/*
 * knapsack.c — 0/1 Knapsack via bottom-up DP.
 * Demo uses the same instance as Trace 2 in 03-traces.md.
 *
 * Build: gcc -Wall -Wextra -std=c11 -o knapsack knapsack.c
 */
#include <stdio.h>

static int max_i(int a, int b) {
    if (a > b) {
        return a;
    }
    return b;
}

/* Returns max value attainable; prints the full DP table. */
int knapsack(int n, int W, const int wt[], const int val[]) {
    int dp[n + 1][W + 1];

    for (int i = 0; i <= n; i++) {
        for (int w = 0; w <= W; w++) {
            if (i == 0 || w == 0) {
                /* Base case: no items or no capacity → 0 value. */
                dp[i][w] = 0;
                continue;
            }

            int weight_i = wt[i - 1];
            int value_i  = val[i - 1];

            if (weight_i <= w) {
                int skip = dp[i - 1][w];
                int take = dp[i - 1][w - weight_i] + value_i;
                dp[i][w] = max_i(skip, take);
            } else {
                /* Item i doesn't fit — must skip. */
                dp[i][w] = dp[i - 1][w];
            }
        }
    }

    /* Pretty-print the table. */
    printf("       ");
    for (int w = 0; w <= W; w++) {
        printf(" w=%-2d", w);
    }
    printf("\n");

    for (int i = 0; i <= n; i++) {
        printf("i=%d:  ", i);
        for (int w = 0; w <= W; w++) {
            printf(" %4d", dp[i][w]);
        }
        printf("\n");
    }

    return dp[n][W];
}

int main(void) {
    int wt[]  = {2, 3, 4, 5};
    int val[] = {3, 4, 5, 6};
    int n = 4;
    int W = 5;

    printf("=== 0/1 Knapsack (W=%d) ===\n", W);
    printf("Items (w, v): ");
    for (int i = 0; i < n; i++) {
        printf("(%d,%d) ", wt[i], val[i]);
    }
    printf("\n\n");

    int best = knapsack(n, W, wt, val);
    printf("\nMax value = %d   (expected 7)\n", best);
    return 0;
}
