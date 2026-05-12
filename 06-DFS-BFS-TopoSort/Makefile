CC      := gcc
CFLAGS  := -Wall -Wextra -std=c11 -O2

BINS       := bfs dfs toposort
BLANK_BINS := bfs_blank dfs_blank toposort_blank

.PHONY: all clean blanks

all: $(BINS)

bfs:      bfs.c      ; $(CC) $(CFLAGS) -o $@ $<
dfs:      dfs.c      ; $(CC) $(CFLAGS) -o $@ $<
toposort: toposort.c ; $(CC) $(CFLAGS) -o $@ $<

blanks: $(BLANK_BINS)
bfs_blank:      bfs_blank.c      ; $(CC) $(CFLAGS) -o $@ $<
dfs_blank:      dfs_blank.c      ; $(CC) $(CFLAGS) -o $@ $<
toposort_blank: toposort_blank.c ; $(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(BINS) $(BLANK_BINS) *.exe
