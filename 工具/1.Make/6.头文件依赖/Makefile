CC = gcc

SRC = src
OBJ = obj

LIB_SRC = $(wildcard $(SRC)/*/*.c)
LIB_OBJS = $(patsubst $(SRC)/%.c, $(OBJ)/%.o, $(LIB_SRC))
DEPS = $(patsubst %.o, %.d, $(LIB_OBJS))

VPATH = $(SRC):$(wildcard $(SRC)/*)

all: main

main: main.c $(LIB_OBJS)
	$(CC) -o $@ $^

$(OBJ)/%.o: $(SRC)/%.c
	@mkdir -p $(@D)
	$(CC) -MMD -c -o $@ $<

watch:
	find $(SRC) -type f | entr -c make main

print_lib_src:
	@echo LIB_SRC = $(LIB_SRC)

print_lib_objs:
	@echo LIB_OBJS = $(LIB_OBJS)

clean:
	$(RM) -r $(OBJ) main

-include $(DEPS)

.PHONY: all watch clean print_lib_src print_obj_src
