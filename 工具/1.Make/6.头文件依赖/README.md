# 头文件依赖

在上一章[检测源文件](../5.检测源文件/README.md)中，我们让 Makefile 自动检测源文件，并把目标文件统一输出到 `obj` 目录

但还有一个问题：**修改头文件后，Make 不会重新编译依赖它的源文件**

## 问题

假设编译完成后修改代码，再重新编译。

如果修改的是 `.c` 源文件，没有任何问题：

```diff
 void debug(const char *msg)
 {
-    printf("DEBUG: %s\n", msg);
+    printf("HELLO: %s\n", msg);
 }
```

此时重新编译正常：

```bash
$ make
gcc -c -o obj/debug/debug.o src/debug/debug.c
gcc -o main src/main.c obj/add/add.o obj/debug/debug.o
```

但如果修改的是 `.h` 头文件，就会出问题：

```diff
 #include <stdio.h>

-void debug(const char *msg);
+void debug(const char *m);
```

此时再次编译没有任何反应：

```bash
$ make
make: Nothing to be done for 'all'.
```

原因在于：Make 只根据规则里写出的前置条件判断目标是否过期，而当前的编译规则只依赖 `.c`：

```Makefile
$(OBJ)/%.o: $(SRC)/%.c
```

`debug.h` 并不在前置条件中，所以即使它被修改，Make 也认为 `debug.o` 是最新的

## `-MMD` 参数

`-MMD` 是 GCC 的一个参数：编译时额外生成一个 `.d` 文件，记录该源文件依赖的头文件

```Makefile
$(OBJ)/%.o: $(SRC)/%.c
	@mkdir -p $(@D)
	$(CC) -MMD -c -o $@ $<
```

此时重新编译，会在各模块的目标文件目录下看到同名的 `.d` 文件：

```text
.
├── main
├── Makefile
├── obj
│   ├── add
│   │   ├── add.d
│   │   └── add.o
│   └── debug
│       ├── debug.d
│       └── debug.o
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

`add.d` 和 `debug.d` 的内容就是一条标准的 Makefile 规则：

```bash
$ cat obj/add/add.d
obj/add/add.o: src/add/add.c src/add/add.h
$ cat obj/debug/debug.d
obj/debug/debug.o: src/debug/debug.c src/debug/debug.h
```

也就是说，`.d` 文件记录了每个 `.o` 依赖于哪些 `.c` 和 `.h`。

- `-MD` 同样会生成依赖文件，但它会把系统头文件 (如 `stdio.h`) 也包含进去；`-MMD` 则忽略系统头文件，只记录项目自身的依赖，因此更常用

## 引入依赖关系

既然 `.d` 文件本身就是 Makefile 规则，直接用 `include` 把它们引入主 Makefile 即可：

```Makefile
DEPS = $(patsubst %.o, %.d, $(LIB_OBJS))
include $(DEPS)
```

- `DEPS` 借助 `patsubst` 把每个 `.o` 路径替换成对应的 `.d` 路径，例如 `obj/add/add.o` → `obj/add/add.d`

此时修改头文件后再编译，对应的目标文件就会被正确重新编译：

```bash
$ make
gcc -MMD -c -o obj/debug/debug.o src/debug/debug.c
gcc -o main src/main.c obj/add/add.o obj/debug/debug.o
```

但这样写还有一个问题：全新编译时 `.d` 文件尚不存在，`include` 找不到文件会直接报错

```bash
$ make
Makefile:33: obj/add/add.d: No such file or directory
make: *** No rule to make target 'obj/add/add.d'.  Stop.
```

这是因为 `.d` 文件由编译过程生成，在第一次编译之前并不存在

## 忽略文件不存在

把 `include` 改成 `-include`：文件不存在时不会报错，而是静默跳过

```Makefile
-include $(DEPS)
```

此时全新编译就能正常通过：

```bash
$ make clean
rm -f -r obj main
$ make
gcc -MMD -c -o obj/add/add.o src/add/add.c
gcc -MMD -c -o obj/debug/debug.o src/debug/debug.c
gcc -o main src/main.c obj/add/add.o obj/debug/debug.o
```
