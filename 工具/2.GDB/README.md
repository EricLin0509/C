# GDB

GDB (GNU Debugger) 是 GNU 项目提供的调试器，常用于调试 C/C++ 等语言编写的程序

## 加载程序

可以直接运行 `gdb <程序名>`，也可以在 `gdb` 终端中输入 `file <程序名>` 加载程序：

```bash
$ gdb debug
(gdb) file debug
```

不过此时会出现一条警告：

```bash
Downloading separate debug info for debug
(No debugging symbols found in debug)
```

这是因为默认情况下，编译器为了减小可执行文件的体积，不会生成调试符号信息，而 GDB 需要这些符号才能正常工作

## 编译时添加调试符号

使用 `gcc` 或 `clang` 编译时，加上 `-g` 选项即可生成调试符号：

```bash
$ gcc -g debug.c -o debug
```

重新加载程序后，GDB 就能正常读取符号了：

```bash
Reading symbols from debug...
```

## 运行程序

在 `gdb` 终端输入 `run` 即可运行程序：

```bash
(gdb) run
Debuginfod has been enabled.
To make this setting permanent, add 'set debuginfod enabled on' to .gdbinit.
Downloading separate debug info for /lib64/ld-linux-x86-64.so.2
Downloading separate debug info for system-supplied DSO at 0x7ffff7fbf000                   
Downloading separate debug info for /usr/lib/libc.so.6                                      
[Thread debugging using libthread_db enabled]                                               
Using host libthread_db library "/usr/lib/libthread_db.so.1".
Hello World!
[Inferior 1 (process 20605) exited normally]
```

## 列出源代码

在 `gdb` 终端输入 `list` 即可列出当前函数的源代码：

```bash
(gdb) list
1       #include <stdio.h>
2
3       int main() {
4           char *str = "Hello World!";
5           printf("%s\n", str);
6           return 0;
7       }
```

## 单步调试

单步调试前，先在 `gdb` 终端输入 `start`，让程序从头开始运行：

```bash
(gdb) start
Debuginfod has been enabled.
To make this setting permanent, add 'set debuginfod enabled on' to .gdbinit.
[Thread debugging using libthread_db enabled]
Using host libthread_db library "/usr/lib/libthread_db.so.1".

Temporary breakpoint 1, main () at debug.c:4
4           char *str = "Hello World!";
```

此时程序会暂停在第 4 行，接着输入 `next` 即可逐行执行：

```bash
(gdb) next
5           printf("%s\n", str);
(gdb) next
Hello World!
6           return 0;
(gdb) next
7       }
(gdb) next
0x00007ffff7c27a41 in ?? () from /usr/lib/libc.so.6
(gdb) next
❌️ Cannot find bounds of current function
(gdb) 
```

### TUI 模式

在 `gdb` 终端按下 `Ctrl + x + 1` 即可切换到 TUI 模式：

![tui_step1](imgs/tui_step1.png)

切换后，当前正在执行的行会被同时高亮显示：

![tui_step2](imgs/tui_step2.png)

## 查看变量

在 `gdb` 终端输入 `print <变量名>` 即可查看**已初始化变量**的值：

![print_step1](imgs/print_step1.png)

![print_step2](imgs/print_step2.png)

输出中包含两项内容：

- `0x555555556004`：变量的地址
- `"Hello World!"`：变量的值

## 步入函数

在 `gdb` 终端输入 `step` (缩写 `s`) 即可**步入**函数：若当前行调用了函数，GDB 会进入该函数内部，停在其第一条可执行语句上，而不是像 `next` 那样把整个函数当作一步执行完。若当前行没有函数调用，`step` 与 `next` 的效果相同

需要注意的是，`step` 会进入**任何**被调用的函数，包括没有调试符号的库函数。例如在 `printf("%s\n", str);` 这一行执行 `step`，会直接跳入 `libc` 中的 `printf`；此时由于缺少调试符号，GDB 无法按源码行继续单步，只能看到地址和函数名

常用的配套命令：

- `finish` (`fin`)：让当前函数执行完并返回，回到调用它的位置，适合从库函数中退出
- `up` / `down`：在调用栈的栈帧之间上下切换，查看不同层的代码与变量
- `stepi` (`si`)：以**机器指令**而非源码行为单位单步，适用于汇编层或没有源码的位置

![step_step1](imgs/step_step1.png)

![step_step2](imgs/step_step2.png)

### backtrace

在 `gdb` 终端输入 `backtrace` (缩写 `bt`) 即可查看当前的**调用栈**，也就是程序一步步执行到当前位置的完整过程：

![backtrace](imgs/backtrace.png)

输出中每一行对应一个栈帧 (frame)，自上而下依次是当前函数及其调用者，越往下越接近程序的入口：

- 每行通常包含帧编号、函数名、参数，以及对应的源文件和行号
- `#0` 表示当前所在的帧，`#1` 表示调用 `#0` 的函数，依此类推
- 若函数名显示为 `??` 且没有源码行号，说明该处没有调试符号 (常见于库函数)

常用的配套命令：

- `backtrace full` (`bt full`)：在每一帧中额外显示局部变量的值
- `frame <编号>` (`f <编号>`)：切换到指定编号的帧，之后可用 `list` 查看该帧的源码、用 `print` 查看该帧的变量
- `up` / `down`：相对当前帧向上 (调用者) 或向下 (被调用者) 移动一帧

## 段错误

假设有如下代码：

```c
int *px = NULL;

void foo()
{
    printf("foo\n");
    *px = 100;
}
```

![segfault](imgs/segfault.png)

运行后 GDB 会报告段错误，并定位到发生段错误的那一行

## 设置断点

使用 `break <函数名/行号>` 即可在指定函数或行号处设置断点：

![breakpoint](imgs/breakpoint.png)

- 使用 `info breakpoints` 可以查看所有断点

执行 `run` 后，程序一旦遇到断点就会自动暂停在断点处：

![breakpoint_run](imgs/breakpoint_run.png)

### 继续执行

使用 `continue` 即可继续运行程序，直到遇到下一个断点或程序结束：

![continue](imgs/continue.png)

### 删除断点

使用 `delete <断点编号>` 即可删除指定断点：

![delete_breakpoint](imgs/delete_breakpoint.png)

## 修改已初始化的变量值

在 `gdb` 终端输入 `set <变量名> = <新值>` 即可修改指定变量的值：

> [!WARNING]
> 此操作会直接修改内存中的值，可能导致程序行为异常

![set](imgs/set.png)

可以看到，执行 `set *str='h'` 后，`str` 的首字母被修改为 `h`