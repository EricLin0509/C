CC = gcc

all: main

%: %.c
	$(CC) -o $@ $^

clean:
	$(RM) *.o main

.PHONY: all clean