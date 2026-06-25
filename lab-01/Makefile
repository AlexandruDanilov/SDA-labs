CC := gcc
CFLAGS := -Wall -Wextra
TARGETS := linked_lists

.PHONY: build clean

build: $(TARGETS)

linked_lists: linked_lists.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -rf $(TARGETS) $(TARGETS:%=%.dSYM)
