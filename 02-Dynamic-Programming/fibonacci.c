/*
 * fibonacci.c — Naive vs. memoized vs. tabulated Fibonacci.
 * Demo prints F(0)..F(10) and shows the call count blow-up of naive recursion.
 *
 * Build: gcc -Wall -Wextra -std=c11 -o fibonacci fibonacci.c
 */
#include <stdio.h>
#include <string.h>

#define MAXN 100

/* Count of recursive calls — set per F(n) call in main, used only for naive_fib. */
static long naive_calls;

/* Plain recursive Fibonacci. Time = O(phi^n) ≈ O(1.618^n). */
long fib_naive(int n) {
    naive_calls++;
    if (n < 2) {
        return n;
    }
    return fib_naive(n - 1) + fib_naive(n - 2);
}

/* Memoized Fibonacci. memo[] is shared; initialize to -1 in main(). */
static long memo[MAXN];

long fib_memo(int n) {
    if (n < 2) {
        return n;
    }
    if (memo[n] != -1) {
        return memo[n];
    }
    memo[n] = fib_memo(n - 1) + fib_memo(n - 2);
    return memo[n];
}

/* Bottom-up tabulation. Prints each dp[i] so you can match Trace 1. */
long fib_tab(int n) {
    if (n < 2) {
        return n;
    }

    long dp[MAXN];
    dp[0] = 0;
    dp[1] = 1;

    for (int i = 2; i <= n; i++) {
        dp[i] = dp[i - 1] + dp[i - 2];
        printf("  dp[%d] = dp[%d] + dp[%d] = %ld + %ld = %ld\n",
               i, i - 1, i - 2, dp[i - 1], dp[i - 2], dp[i]);
    }
    return dp[n];
}

/* O(1) space tabulation — only the last two values are needed. */
long fib_tab_const(int n) {
    if (n < 2) {
        return n;
    }

    long a = 0;
    long b = 1;
    for (int i = 2; i <= n; i++) {
        long c = a + b;
        a = b;
        b = c;
    }
    return b;
}

int main(void) {
    printf("=== Naive recursion (call counts blow up) ===\n");
    for (int n = 0; n <= 10; n++) {
        naive_calls = 0;
        long v = fib_naive(n);
        printf("  F(%2d) = %3ld    (calls = %ld)\n", n, v, naive_calls);
    }

    printf("\n=== Tabulation, n = 6 (matches Trace 1) ===\n");
    long v = fib_tab(6);
    printf("F(6) = %ld\n", v);

    printf("\n=== Memoization, F(50) ===\n");
    memset(memo, -1, sizeof(memo));
    printf("F(50) = %ld\n", fib_memo(50));

    printf("\n=== O(1) space tabulation, F(50) ===\n");
    printf("F(50) = %ld\n", fib_tab_const(50));

    return 0;
}
