CC      := gcc
CFLAGS  := -Wall -Wextra -std=c11 -O2

BINS       := btree bplus_demo
BLANK_BINS := btree_blank

.PHONY: all clean blanks

all: $(BINS)

btree:        btree.c        ; $(CC) $(CFLAGS) -o $@ $<
bplus_demo:   bplus_demo.c   ; $(CC) $(CFLAGS) -o $@ $<

blanks: $(BLANK_BINS)
btree_blank:  btree_blank.c  ; $(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(BINS) $(BLANK_BINS) *.exe
