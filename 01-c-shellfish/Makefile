CC      ?= cc
CFLAGS  ?= -std=c11 -Wall -Wextra -Wpedantic -O2

shellfish: src/shellfish.c
	$(CC) $(CFLAGS) -o $@ $<

run: shellfish
	./shellfish

clean:
	rm -f shellfish

.PHONY: run clean
