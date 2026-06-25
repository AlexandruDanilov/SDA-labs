CC := gcc
CFLAGS := -Wall -Wextra
TARGETS := heap best_k bst

.PHONY: build clean

build: $(TARGETS)

heap: heap.c
	$(CC) $(CFLAGS) $< -o $@

best_k: best_k.c
	$(CC) $(CFLAGS) $< -o $@

bst: bst.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -rf $(TARGETS) $(TARGETS:%=%.dSYM)
