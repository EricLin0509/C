CC = gcc

all: main

main: main.c
	$(CC) -o main main.c

watch:
	ls *.c | entr -c make main

clean:
	$(RM) *.o main

.PHONY: all watch clean