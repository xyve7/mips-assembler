CC = gcc 

CFLAGS = -g -Wall -Wextra -Werror -O2 -std=gnu2x -Isrc/include -march=native
CFILES = $(shell find src -type f -name '*.c')
COBJS = $(patsubst src/%,obj/%,$(CFILES:.c=.o))

OUT = mips-asm 

.PHONY: all clean

bin/$(OUT): $(COBJS)
	mkdir -p "$$(dirname $@)"
	$(CC) $(CFLAGS) $(COBJS) -o $@

obj/%.o: src/%.c
	mkdir -p "$$(dirname $@)"
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf obj bin

