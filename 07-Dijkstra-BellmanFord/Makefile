CC      := gcc
CFLAGS  := -Wall -Wextra -std=c11 -O2

BINS       := dijkstra bellman_ford
BLANK_BINS := dijkstra_blank bellman_ford_blank

.PHONY: all clean blanks

all: $(BINS)

dijkstra:     dijkstra.c     ; $(CC) $(CFLAGS) -o $@ $<
bellman_ford: bellman_ford.c ; $(CC) $(CFLAGS) -o $@ $<

blanks: $(BLANK_BINS)
dijkstra_blank:     dijkstra_blank.c     ; $(CC) $(CFLAGS) -o $@ $<
bellman_ford_blank: bellman_ford_blank.c ; $(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(BINS) $(BLANK_BINS) *.exe
