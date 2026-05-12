/*
 * fibonacci_blank.c — fill in three Fibonacci variants.
 *   Build: gcc -Wall -Wextra -std=c11 -o fibonacci_blank fibonacci_blank.c
 */
#include <stdio.h>
#include <string.h>

#define MAXN 100
static long memo[MAXN];

/* TODO: plain recursive Fibonacci (exponential). */
long fib_naive(int n) { (void)n; return 0; }

/* TODO: memoized Fibonacci using the `memo` array (init to -1 in main). */
long fib_memo(int n) { (void)n; (void)memo; return 0; }

/* TODO: bottom-up tabulation. Print each dp[i] as you fill it. */
long fib_tab(int n) { (void)n; return 0; }

int main(void) {
    memset(memo, -1, sizeof(memo));

    printf("F(6) naive: %ld   (expected 8)\n", fib_naive(6));
    printf("F(6) memo : %ld   (expected 8)\n", fib_memo(6));
    printf("F(6) tab  : %ld   (expected 8)\n", fib_tab(6));
    printf("F(10) tab : %ld   (expected 55)\n", fib_tab(10));
    return 0;
}
