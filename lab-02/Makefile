CC := gcc
CFLAGS := -Wall -Wextra
TARGETS := doubly_linked_lists doubly_linked_lists_prime

.PHONY: build clean

build: $(TARGETS)

doubly_linked_lists: doubly_linked_lists.c
	$(CC) $(CFLAGS) $< -o $@

doubly_linked_lists_prime: doubly_linked_lists_prime.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -rf $(TARGETS) $(TARGETS:%=%.dSYM)
