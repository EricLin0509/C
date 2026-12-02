# Makefile

## 简介

Make是一个工具，它可以根据文件之间的依赖关系，自动编译生成可执行文件

Makefile是一个文件，它包含了编译的规则，它告诉Make如何编译和链接程序

## 语法

```makefile
目标: 依赖
	命令
```

- 目标：要执行的操作或任务
- 依赖 (可选)：生成目标所需要的依赖，它允许以下类型
	- 文件
	- 其他目标
- 命令：要执行的命令
- 规则 = 目标 + 依赖(可选) + 命令(可选)

## 代码示例

假设现在有一个 `main.c` 文件

```c
#include <stdio.h>

int main() {
	printf("Hello World!\n");
	return 0;
}
```

如果要编译 `main.c` 文件，只需要执行 `gcc main.c -o main` 命令

但如果我们有多个文件，甚至生成动态链接库，单独使用命令行就比较麻烦了

那么此时就需要使用一个构建系统来提升构建效率，这里使用 Makefile

### 配置一般规则

假设现在要编译 [main.c](main.c) 文件

```makefile
main: main.c
	gcc -o main main.c
```

执行 `make main` 命令

```bash
$ make main
gcc -o main main.c
```

此时会生成 `main` 可执行文件

### 配置依赖关系

假设现在要编译 [main.c](main.c) 文件并使用依赖文件 [test.c](test.c)

```makefile
main: main.c test.c
	gcc -o main main.c test.c
```

执行 `make main` 命令

```bash
$ make main
gcc -o main main.c test.c
```

### 配置多个规则

假设现在先编译 [test.c](test.c) 生成 `test.o` 中间文件作为依赖文件，再编译 [main.c](main.c) 生成 `main` 可执行文件

```makefile
main: main.c test.o
	gcc -o main main.c test.o

test.o: test.c
	gcc -c test.c -o test.o
```

执行 `make main` 命令

```bash
$ make main
gcc -c test.c -o test.o
gcc -o main main.c test.o
```

### 配置默认规则

在 Make 中，默认目标是 Makefile 中第一个出现的目标，特殊目标 (以 `.` 开头，如 `.SUFFIXES`) 除外

我们通常把 `all` 放在第一个作为默认目标

```makefile
all: main

main: main.c test.o
	gcc -o main main.c test.o

test.o: test.c
	gcc -c test.c -o test.o
```

此时可以直接执行 `make` 命令

```bash
$ make
gcc -c test.c -o test.o
gcc -o main main.c test.o
```

### 配置变量

使用变量可以简化命令

声明变量语法如下

```makefile
变量名 = 值
```
使用变量语法如下

```makefile
$(变量名)
```

```makefile
CC = gcc

all: main

main: main.c test.o
	$(CC) -o main main.c test.o
```

执行 `make` 命令
```bash
$ make
gcc -o main main.c test.o
```

### 清理

使用 `clean` 作为清理目标

```makefile
all: main

main: main.c test.o
	gcc -o main main.c test.o

test.o: test.c
	gcc -c test.c -o test.o

clean:
	$(RM) main test.o
```

- `RM` 是 Make 内置的变量，它默认值是 `rm -f`

执行 `make clean` 命令

```bash
$ make clean
rm -f main test.o
```
此时 `main` 和 `test.o` 文件都被删除了

### 设置伪目标

伪目标是指那些不是文件，而是操作或任务的目标

假设现在项目文件夹里面有个叫 `clean` 的文件

```bash
$ touch clean
```
如果此时执行 `make clean` 命令

```bash
$ make clean
make: 'clean' is up to date.
```

可以看到，`clean` 对应的命令没有被执行

这是因为 Make 默认把目标当作文件，它会先检查**与目标同名的文件**是否存在或者是否过期，如果存在或未过期，就不会执行目标对应的命令

为解决这个问题，我们需要把 `clean` 声明为伪目标

```makefile
.PHONY: clean
```

- `.PHONY` 是 Make 内置的特殊目标 (special target)，用来把列出的目标声明为伪目标

再执行 `make clean` 命令

```bash
$ make clean
rm -f main test.o
```

即使 `clean` 文件存在，也会执行 `clean` 目标对应的命令——删除 `main` 和 `test.o` 文件