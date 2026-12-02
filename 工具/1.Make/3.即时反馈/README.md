# 即时反馈

此次将会配置 Makefile 中的即时反馈功能

## 示例

假设现在要编译 [main.c](main.c) 文件

但我们希望这个文件在保存修改后，能够自动编译生成 `main` 可执行文件

### entr命令

entr 命令可以实现文件的实时监控，当文件发生修改时，会自动执行指定的命令

最简单的示例如下

```bash
ls *.c | entr echo "Source changed"
```

此时，当 `main.c` 文件发生修改时，会自动执行 `echo "Source changed"` 命令

### 配置 Makefile 规则

这里配置为 `watch` 规则

```makefile
watch: main
	ls *.c | entr -c make main

.PHONY: watch
```

- `-c`: 当文件发生修改时，会先清除屏幕，再执行指定的命令

此时执行 `make watch` 后，每当 `main.c` 文件发生修改时，会自动执行 `make main` 命令，编译生成 `main` 可执行文件
