CC := gcc
CFLAGS := -Wall -Wextra
TARGETS := treap

.PHONY: build clean

build: $(TARGETS)

treap: treap.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -rf $(TARGETS) $(TARGETS:%=%.dSYM)
