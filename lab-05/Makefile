CC := gcc
CFLAGS := -Wall -Wextra
TARGETS := binary_tree height

.PHONY: build clean

build: $(TARGETS)

binary_tree: binary_tree.c
	$(CC) $(CFLAGS) $< -o $@

height: height.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -rf $(TARGETS) $(TARGETS:%=%.dSYM)
