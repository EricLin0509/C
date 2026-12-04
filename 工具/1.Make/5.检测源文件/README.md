# 检测源文件

本文介绍如何在 Makefile 中自动检测源文件，并逐步把目标文件整理到独立目录

## 示例

假设当前目录结构如下：

```text
.
├── Makefile
├── README.md
└── src
    ├── debug
    │   ├── debug.c
    │   └── debug.h
    └── main.c
```

此时可以这样编写 Makefile：

```Makefile
CC = gcc
VPATH = src

all: main

main: main.c debug.o
	$(CC) -o $@ $^

debug.o: debug/debug.c
	$(CC) -c -o $@ $<

watch:
	find src -type f | entr -c make main

clean:
	$(RM) *.o main

.PHONY: all watch clean
```

如果现在再添加一个 `add` 库：

```text
.
├── Makefile
├── README.md
└── src
    ├── add
    │   ├── add.c
    │   └── add.h
    ├── debug
    │   ├── debug.c
    │   └── debug.h
    └── main.c
```

那么 Makefile 中还需要额外补一条 `add` 规则

但这样并不优雅——每新增一个库，都要在 Makefile 中手动加一条规则

### wildcard 函数

`wildcard` 是 Makefile 的内置函数，用于按模式匹配文件：

```Makefile
SRC = src
LIB_SRC = $(wildcard $(SRC)/*/*.c)

print_lib_src:
	@echo LIB_SRC = $(LIB_SRC)
```

其中 `@` 表示不输出命令本身，只输出命令执行的结果

运行 `make print_lib_src` 即可查看所有库源文件的路径：

```text
LIB_SRC = src/add/add.c src/debug/debug.c
```

因此只需在 `VPATH` 中借助 `wildcard` 自动加入所有子目录：

```Makefile
CC = gcc

SRC = src
LIB_SRC = $(wildcard $(SRC)/*/*.c)

VPATH = $(SRC):$(wildcard $(SRC)/*) # 自动添加所有子目录

all: main

main: main.c debug.o add.o
	$(CC) -o $@ $^

debug.o: debug.c
	$(CC) -c -o $@ $<

add.o: add.c
	$(CC) -c -o $@ $<

watch:
	find $(SRC) -type f | entr -c make main

print_lib_src:
	@echo LIB_SRC = $(LIB_SRC)

clean:
	$(RM) *.o main

.PHONY: all watch clean print_lib_src
```

其中 `$(wildcard $(SRC)/*)` 会列出 `src` 下的所有条目 (含各子目录)，所以 `$(SRC):$(wildcard $(SRC)/*)` 相当于把 `SRC` 及其所有子目录一并加入 `VPATH`

此时再次编译即可正常通过：

```bash
$ make
gcc -c -o debug.o src/debug/debug.c
gcc -c -o add.o src/add/add.c
gcc -o main src/main.c debug.o add.o
```

## 将目标文件输出到独立目录

但这样仍有问题——所有目标文件 (`.o`) 都输出在根目录下

项目规模变大后，目标文件越来越多，根目录会变得混乱

因此希望把所有目标文件统一输出到单独的目录 (如 `obj`) 下

### patsubst 函数

`patsubst` 是 Makefile 的模式替换函数，用于将符合 `%` 模式的单词替换为新的形式

它接收三个参数：

```Makefile
$(patsubst <模式>, <替换>, <文本>)
```

若要把 `src/*/*.c` 全部替换为 `obj/*/*.o`，可以这样写：

```Makefile
SRC = src
OBJ = obj

LIB_SRC = $(wildcard $(SRC)/*/*.c)
LIB_OBJS = $(patsubst $(SRC)/%.c, $(OBJ)/%.o, $(LIB_SRC))

print_lib_objs:
	@echo LIB_OBJS = $(LIB_OBJS)
```

- `%` 是模式中的通配符，匹配单词中的任意一段字符

运行 `make print_lib_objs` 得到的便是目标文件的路径：

```text
LIB_OBJS = obj/add/add.o obj/debug/debug.o
```

这样 `debug` 和 `add` 的编译规则就能合并为一条模式规则：

```Makefile
CC = gcc

SRC = src
OBJ = obj

LIB_SRC = $(wildcard $(SRC)/*/*.c)
LIB_OBJS = $(patsubst $(SRC)/%.c, $(OBJ)/%.o, $(LIB_SRC))

VPATH = $(SRC):$(wildcard $(SRC)/*)

all: main

main: main.c $(LIB_OBJS)
	$(CC) -o $@ $^

$(OBJ)/%.o: $(SRC)/%.c
	@mkdir -p $(@D) # 确保目标文件所在目录存在
	$(CC) -c -o $@ $<

watch:
	find $(SRC) -type f | entr -c make main

print_lib_src:
	@echo LIB_SRC = $(LIB_SRC)

print_lib_objs:
	@echo LIB_OBJS = $(LIB_OBJS)

clean:
	$(RM) -r $(OBJ) main

.PHONY: all watch clean print_lib_src print_lib_objs
```

- `$(@D)` 表示目标文件 `$@` 所在的目录 (不含文件名)，用于在编译前创建对应目录
