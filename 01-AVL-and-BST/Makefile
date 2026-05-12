CC      := gcc
CFLAGS  := -Wall -Wextra -std=c11 -O2

BINS       := bst avl
BLANK_BINS := bst_blank avl_blank

.PHONY: all clean blanks

all: $(BINS)

bst: bst.c
	$(CC) $(CFLAGS) -o $@ $<

avl: avl.c
	$(CC) $(CFLAGS) -o $@ $<

blanks: $(BLANK_BINS)

bst_blank: bst_blank.c
	$(CC) $(CFLAGS) -o $@ $<

avl_blank: avl_blank.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(BINS) $(BLANK_BINS) *.exe
