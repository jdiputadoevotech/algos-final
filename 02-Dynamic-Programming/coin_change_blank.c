/*
 * coin_change_blank.c — fill in the Coin Change DP.
 *   Build: gcc -Wall -Wextra -std=c11 -o coin_change_blank coin_change_blank.c
 */
#include <stdio.h>

/* TODO: minimum number of coins to make `amount` using denominations coins[0..n-1]
 * (unlimited supply per denomination). Return -1 if impossible.
 *
 * Recurrence: dp[0] = 0
 *             dp[x] = 1 + min over c in coins, c<=x of dp[x - c]   (∞ if none)
 */
int coin_change(int amount, int n, const int coins[]) {
    (void)amount; (void)n; (void)coins;
    return -1;
}

int main(void) {
    int coins[] = {1, 3, 4};
    printf("coins {1,3,4}, amount 6 -> %d   (expected 2)\n",
           coin_change(6, 3, coins));

    int coins2[] = {2};
    printf("coins {2}, amount 3 -> %d   (expected -1, impossible)\n",
           coin_change(3, 1, coins2));
    return 0;
}
