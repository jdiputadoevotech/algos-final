/*
 * knapsack_blank.c — fill in the 0/1 Knapsack DP.
 *   Build: gcc -Wall -Wextra -std=c11 -o knapsack_blank knapsack_blank.c
 */
#include <stdio.h>

/* TODO: bottom-up 0/1 Knapsack.
 * Inputs: n items with weights wt[i] and values val[i], capacity W.
 * Output: maximum total value of a subset with weight <= W (each item at most once).
 * Recurrence:
 *   dp[i][w] = max( dp[i-1][w],  dp[i-1][w-wt[i-1]] + val[i-1] )  if wt[i-1] <= w
 *            = dp[i-1][w]                                          otherwise
 */
int knapsack(int n, int W, const int wt[], const int val[]) {
    (void)n; (void)W; (void)wt; (void)val;
    return 0;
}

int main(void) {
    int wt[]  = {2, 3, 4, 5};
    int val[] = {3, 4, 5, 6};
    int n = 4, W = 5;
    printf("Max value = %d   (expected 7)\n", knapsack(n, W, wt, val));
    return 0;
}
