CC      := gcc
CFLAGS  := -Wall -Wextra -std=c11 -O2

BINS       := floyd_warshall johnsons
BLANK_BINS := floyd_warshall_blank johnsons_blank

.PHONY: all clean blanks

all: $(BINS)

floyd_warshall: floyd_warshall.c ; $(CC) $(CFLAGS) -o $@ $<
johnsons:       johnsons.c       ; $(CC) $(CFLAGS) -o $@ $<

blanks: $(BLANK_BINS)
floyd_warshall_blank: floyd_warshall_blank.c ; $(CC) $(CFLAGS) -o $@ $<
johnsons_blank:       johnsons_blank.c       ; $(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(BINS) $(BLANK_BINS) *.exe
