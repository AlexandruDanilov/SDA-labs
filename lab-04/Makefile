CC := gcc
CFLAGS := -Wall -Wextra
TARGETS := hashtable

.PHONY: build clean

build: $(TARGETS)

hashtable: hashtable.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -rf $(TARGETS) $(TARGETS:%=%.dSYM)
