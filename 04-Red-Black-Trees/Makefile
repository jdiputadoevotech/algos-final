CC      := gcc
CFLAGS  := -Wall -Wextra -std=c11 -O2

BINS       := rbtree
BLANK_BINS := rbtree_blank

.PHONY: all clean blanks

all: $(BINS)

rbtree:       rbtree.c       ; $(CC) $(CFLAGS) -o $@ $<
blanks: $(BLANK_BINS)
rbtree_blank: rbtree_blank.c ; $(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(BINS) $(BLANK_BINS) *.exe
