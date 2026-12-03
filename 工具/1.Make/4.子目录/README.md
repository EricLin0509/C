# 子目录

本章处理源码放在子目录时的 Makefile 写法问题

## 示例

将 `main.c` 移入 `src` 目录后，直接执行 `make` 会报错：

```bash
$ make
make: *** No rule to make target 'main.c', needed by 'main'.  Stop.
```

原因在于：make 默认只在当前目录查找依赖文件，不会主动进入 `src` 目录

### 显式添加 `src/` 前缀

在 `main` 规则中直接写出完整路径：

```makefile
main: src/main.c
	$(CC) -o main src/main.c
```

这样可以正常编译，但并不优雅：路径同时散落在依赖列表和命令中，一旦新增源文件，就需要逐处修改

### 使用 `VPATH` 变量

`VPATH` 是 make 的内建变量，用于指定额外的文件搜索路径，默认值为空字符串 (即只在当前目录查找)

```makefile
VPATH = src
```

需要注意，`VPATH` 只影响 make **查找依赖文件**的过程，它既不会移动文件，也不会改写命令中的字符串。因此下面这种写法仍然会失败：

```makefile
main: main.c
	$(CC) -o main main.c
```

依赖 `main.c` 能被成功定位 (规则不再报错)，但传递给 gcc 的依然是字面量 `main.c`，而当前目录下并不存在该文件。正确做法是改用自动变量，把 make 解析出的真实路径传给命令：

```makefile
VPATH = src

main: main.c
	$(CC) -o $@ $^
```

- `$@`：目标文件名
- `$^`：所有依赖文件，此处展开为 `src/main.c`

若依赖只有一个，用 `$<` (第一个依赖)效果相同；依赖有多个时，`$^` 会把它们全部列出

### 修复 `watch` 规则

`watch` 规则同样只扫描当前目录，而 `.c` 文件实际位于 `src` 下，`entr` 会收到空列表而什么也不做。改用 `find` 递归收集文件即可：

```makefile
watch:
	find src -type f | entr -c make main
```