CC := gcc
CFLAGS := -Wall -Wextra
TARGETS := trie

.PHONY: build clean

build: $(TARGETS)

trie: trie.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -rf $(TARGETS) $(TARGETS:%=%.dSYM)
