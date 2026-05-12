/*
 * coin_change.c — Minimum coins to make `amount` from coins[] (unlimited supply).
 * Demo uses coins {1, 3, 4}, amount 6 (matches Trace 4 in 03-traces.md).
 *
 * Build: gcc -Wall -Wextra -std=c11 -o coin_change coin_change.c
 */
#include <stdio.h>
#include <limits.h>

#define INF (INT_MAX / 2)

/* Returns the min number of coins, or -1 if no combination works. */
int coin_change(int amount, int n, const int coins[]) {
    int dp[amount + 1];
    dp[0] = 0;
    for (int x = 1; x <= amount; x++) {
        dp[x] = INF;
    }

    for (int x = 1; x <= amount; x++) {
        printf("  Filling dp[%d]:", x);

        for (int i = 0; i < n; i++) {
            int c = coins[i];
            if (c > x) {
                continue;
            }
            int candidate = dp[x - c] + 1;
            if (candidate < dp[x]) {
                dp[x] = candidate;
                printf(" (coin %d, dp[%d]+1=%d)", c, x - c, dp[x]);
            }
        }
        printf("  -> dp[%d] = %d\n", x, dp[x]);
    }

    if (dp[amount] >= INF) {
        return -1;
    }
    return dp[amount];
}

int main(void) {
    int coins[] = {1, 3, 4};
    int n = 3;
    int amount = 6;

    printf("=== Coin Change: coins = {1, 3, 4}, amount = %d ===\n", amount);
    int ans = coin_change(amount, n, coins);
    printf("\nMin coins = %d   (expected 2)\n", ans);

    /* Greedy comparison: take the largest coin that still fits. */
    int greedy = 0;
    int left = amount;
    while (left > 0) {
        for (int i = n - 1; i >= 0; i--) {
            if (coins[i] <= left) {
                left -= coins[i];
                greedy++;
                break;
            }
        }
    }
    printf("Greedy would use %d coins (worse than DP).\n", greedy);
    return 0;
}
