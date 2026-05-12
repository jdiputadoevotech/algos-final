CC      := gcc
CFLAGS  := -Wall -Wextra -std=c11 -O2

BINS       := fibonacci knapsack lcs coin_change
BLANK_BINS := fibonacci_blank knapsack_blank lcs_blank coin_change_blank

.PHONY: all clean blanks

all: $(BINS)

fibonacci:   fibonacci.c   ; $(CC) $(CFLAGS) -o $@ $<
knapsack:    knapsack.c    ; $(CC) $(CFLAGS) -o $@ $<
lcs:         lcs.c         ; $(CC) $(CFLAGS) -o $@ $<
coin_change: coin_change.c ; $(CC) $(CFLAGS) -o $@ $<

blanks: $(BLANK_BINS)

fibonacci_blank:   fibonacci_blank.c   ; $(CC) $(CFLAGS) -o $@ $<
knapsack_blank:    knapsack_blank.c    ; $(CC) $(CFLAGS) -o $@ $<
lcs_blank:         lcs_blank.c         ; $(CC) $(CFLAGS) -o $@ $<
coin_change_blank: coin_change_blank.c ; $(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(BINS) $(BLANK_BINS) *.exe
