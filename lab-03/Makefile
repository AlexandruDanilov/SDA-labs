CC := gcc
CFLAGS := -Wall -Wextra
TARGETS := stack queue

.PHONY: build clean

build: $(TARGETS)

stack: stack.c
	$(CC) $(CFLAGS) $< -o $@

queue: queue.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -rf $(TARGETS) $(TARGETS:%=%.dSYM)
