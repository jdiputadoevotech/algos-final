CC      := gcc
CFLAGS  := -Wall -Wextra -std=c11 -O2

BINS       := skiplist
BLANK_BINS := skiplist_blank

.PHONY: all clean blanks

all: $(BINS)

skiplist:       skiplist.c       ; $(CC) $(CFLAGS) -o $@ $<
blanks: $(BLANK_BINS)
skiplist_blank: skiplist_blank.c ; $(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(BINS) $(BLANK_BINS) *.exe
