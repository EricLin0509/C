CC = gcc
VPATH = src

all: main

main: main.c
	$(CC) -o $@ $<

watch:
	find src -type f | entr -c make main

clean:
	$(RM) *.o main

.PHONY: all watch clean