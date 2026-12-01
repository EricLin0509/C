# binutils

binutils 是 GNU 工具链中的一套二进制工具集，主要用于处理目标文件 (`.o`)、静态库 (`.a`)、可执行文件以及 ELF 格式的二进制文件。它既是编译器 (如 gcc) 背后负责汇编与链接的底层工具，也可以作为独立的命令行工具直接使用

它提供以下常用工具：

- `strings`：用于提取二进制文件中的字符串
- `readelf`：用于读取 ELF 文件信息
- `objdump`：用于反汇编二进制文件
- `strip`：用于移除二进制文件中的符号表


## 示例

假设有这样一段代码

```c
#include <stdio.h>
#include <string.h>

int global_var = 100;

int main(int argc, char *argv[]) {
    if (argc < 1) return 1;

    if (strcmp(argv[1], "Password") == 0)
        printf("Welcome!\n");
    else
        printf("Wrong password, try again!\n");
    
    return 0;
}
```

使用以下命令编译

```bash
$ gcc -g bin.c -o bin
```

会生成一个名为 `bin` 的可执行文件

不过它是一个二进制文件，无法直接查看其中的内容

有什么办法可以查看它的内容呢？

答案就是使用 `binutils` 工具集

### strings

`strings` 命令可以提取二进制文件中的所有字符串

```bash
$ strings bin
0/lib64/ld-linux-x86-64.so.2
puts
__libc_start_main
__cxa_finalize
strcmp
libc.so.6
GLIBC_2.2.5
GLIBC_2.34
_ITM_deregisterTMCloneTable
__gmon_start__
_ITM_registerTMCloneTable
PTE1
u3UH
Password
Welcome!
Wrong password, try again!

......
```

可以看到，硬编码的密码 `Password` 被直接提取了出来

### readelf

它可以读取 ELF 文件的以下信息

- Symbol Table: 符号表
- Segments: 段表

#### 读取符号表

符号表 (Symbol Table) 是 ELF 文件中用来描述「符号」的表格。所谓符号，是程序中函数名、全局变量名、文件名等的统称，例如 `main`、`global_var`、`printf` 等

符号表的每个条目都记录了一个符号的名字、地址、大小、类型、绑定方式、可见性以及所在的节，链接器正是依靠它完成「这个名字到底指向哪个地址」的解析

ELF 中通常包含两张符号表

- `.symtab`：静态符号表，在编译和链接阶段使用，也常用于调试；执行 `strip` 命令后会被移除
- `.dynsym`：动态符号表，在程序运行时由动态链接器 (如 `ld-linux`) 使用，用于解析外部库中的符号 (如 `printf`)

使用 `--symbols` 选项即可读取符号表

```bash
$ readelf --symbols bin
Symbol table '.dynsym' contains 8 entries:
   Num:    Value          Size Type    Bind   Vis      Ndx Name
     0: 0000000000000000     0 NOTYPE  LOCAL  DEFAULT  UND 
     1: 0000000000000000     0 FUNC    GLOBAL DEFAULT  UND _[...]@GLIBC_2.34 (2)
     2: 0000000000000000     0 NOTYPE  WEAK   DEFAULT  UND _ITM_deregisterT[...]
     3: 0000000000000000     0 FUNC    GLOBAL DEFAULT  UND puts@GLIBC_2.2.5 (3)
     4: 0000000000000000     0 FUNC    GLOBAL DEFAULT  UND [...]@GLIBC_2.2.5 (3)
     5: 0000000000000000     0 NOTYPE  WEAK   DEFAULT  UND __gmon_start__
     6: 0000000000000000     0 NOTYPE  WEAK   DEFAULT  UND _ITM_registerTMC[...]
     7: 0000000000000000     0 FUNC    WEAK   DEFAULT  UND [...]@GLIBC_2.2.5 (3)

Symbol table '.symtab' contains 38 entries:
   Num:    Value          Size Type    Bind   Vis      Ndx Name
     0: 0000000000000000     0 NOTYPE  LOCAL  DEFAULT  UND 
     1: 0000000000000000     0 FILE    LOCAL  DEFAULT  ABS Scrt1.o
     2: 00000000000021a0    32 OBJECT  LOCAL  DEFAULT   19 __abi_tag
     3: 0000000000000000     0 FILE    LOCAL  DEFAULT  ABS crtbeginS.o
     4: 0000000000001080     0 FUNC    LOCAL  DEFAULT   12 deregister_tm_clones
     5: 00000000000010b0     0 FUNC    LOCAL  DEFAULT   12 register_tm_clones
     6: 00000000000010f0     0 FUNC    LOCAL  DEFAULT   12 __do_global_dtors_aux
     7: 0000000000004024     1 OBJECT  LOCAL  DEFAULT   26 completed.0
     8: 0000000000003dd8     0 OBJECT  LOCAL  DEFAULT   21 __do_global_dtor[...]
     9: 0000000000001140     0 FUNC    LOCAL  DEFAULT   12 frame_dummy
    10: 0000000000003dd0     0 OBJECT  LOCAL  DEFAULT   20 __frame_dummy_in[...]

......
```

各列含义如下

- `Num`: 符号索引
    - 含义：该符号在符号表中的顺序索引编号
    - 常见取值：`0`、`1`、`2`、... (`0` 始终是一个预留的空条目)
- `Value`: 符号地址
    - 含义：视文件类型而定，该值要么是符号的虚拟内存地址 (在可执行文件/共享库中)，要么是符号在某个节 (section) 内的字节偏移量 (在可重定位的 .o 文件中)
    - 常见取值：十六进制地址 (例如 `0000000000001080`)；对于未定义（`UND`）符号及文件（`FILE`）符号，该值为 `0`
- `Size`: 符号大小
    - 含义：符号所占的大小 (以字节为单位)，例如变量在内存中占用的空间，或函数机器代码的长度
    - 常见取值：表示字节数的整数 (例如，对于 32 字节的对象，该值为 `32`)；若大小未知或不适用，则为 `0`
- `Type`: 符号类型
    - 含义：表示该符号所代表的实体类型
    - 常见类型：
        - `NOTYPE`: 类型未指定 (常用于标签或占位条目)
        - `OBJECT`: 数据对象，例如静态/全局变量、数组或常量等
        - `FUNC`: 函数或可执行代码 (例如 `printf`)
        - `SECTION`: 代表 ELF 节本身 (主要用于重定位)
        - `FILE`: 源文件或目标文件的名称 (始终为 `LOCAL`，且具有 `ABS` 索引)
        - `COMMON`: 尚未分配到段 (section) 中的未初始化全局数据
        - `TLS`: 线程本地存储 (Thread-Local Storage, TLS) 变量
- `Bind`: 符号绑定
    - 含义：决定符号的链接可见性，以及链接器如何解析多个文件中重名的符号
    - 常见类型：
        - `LOCAL`: 仅在定义它的目标文件 (object file) 内可见 (类似于 C 语言中的静态变量/函数)，不同文件之间允许重名
        - `GLOBAL`: 对所有参与链接的目标文件可见；若两个目标文件定义了同名的 `GLOBAL` 符号，就会导致“多重定义” (multiple definition) 链接错误
        - `WEAK`: 类似于 `GLOBAL`，但优先级较低；存在同名的 `GLOBAL` 符号时会被其覆盖，若运行时仍未找到定义，则默认取值为 `0`，且不会导致程序崩溃
- `Vis`: 符号可见性
    - 含义：控制在运行时是否将 `GLOBAL` 或 `WEAK` 符号导出到共享库 (.so) 或可执行文件之外
    - 常见类型：
        - `DEFAULT`: 标准可见性；符号会被导出，且可被其他库中的同名符号覆盖 (抢占)
        - `HIDDEN`: 不会被导出到动态符号表 (.dynsym) 中，对最终的二进制文件或共享库而言是私有的
        - `PROTECTED`: 会被导出，对其他模块可见，但同一库内部的调用始终使用其自身的定义
        - `INTERNAL`: 处理器特定的隐藏可见性；无法从定义该符号的模块外部调用或引用
- `Ndx`: 节头索引
    - 含义：符号所在的 ELF 节的索引编号
    - 常见取值：
        - 数字 (如 `12`): `.text` (code)、`.data` (initialized data) 或 `.rodata` (read-only data) 这类实际节的索引
        - `UND` (Undefined): 该符号在此处被引用，但定义在外部文件或库中
        - `ABS` (Absolute): 该符号具有固定的常数值，在链接或重定位过程中不会改变 (用于 `FILE` 符号)
        - `COM` (Common): 尚未初始化且未分配到任何节 (例如 `.bss` 节) 的数据
- `Name`: 符号名称
    - 含义：存储在符号表 (`.strtab` 或 `.dynstr`) 中的符号名称字符串；在 `.dynsym` 中，名称后有时会附加 `@VERSION`，用于指定所需的共享库版本

#### 读取段表

段表 (Segments，也叫程序头表 Program Header Table) 描述的是「程序被加载到内存时应该如何映射」。操作系统加载可执行文件时并不关心代码和数据被拆分成多少个节，而是按照段表把文件中的一段连续区域整体映射到进程的虚拟地址空间中

每个段条目记录了段的类型 (如 `LOAD`、`DYNAMIC`、`INTERP`)、在文件中的偏移、映射到的虚拟地址、文件大小、内存大小、读写执行权限以及对齐要求

因此 `readelf --segments` 的输出末尾还会附带「Section to Segment mapping」，说明哪些节被包含在哪个段中

使用 `--segments` 选项即可读取段表

```bash
$ readelf --segments bin
Elf 文件类型为 DYN (Position-Independent Executable file)
Entry point 0x1050
There are 15 program headers, starting at offset 64

程序头：
  Type           Offset             VirtAddr           PhysAddr
                 FileSiz            MemSiz              Flags  Align
  PHDR           0x0000000000000040 0x0000000000000040 0x0000000000000040
                 0x0000000000000348 0x0000000000000348  R      0x8
  INTERP         0x00000000000003ac 0x00000000000003ac 0x00000000000003ac
                 0x000000000000001c 0x000000000000001c  R      0x1
      [Requesting program interpreter: /lib64/ld-linux-x86-64.so.2]
  LOAD           0x0000000000000000 0x0000000000000000 0x0000000000000000
                 0x0000000000000670 0x0000000000000670  R      0x1000
  LOAD           0x0000000000001000 0x0000000000001000 0x0000000000001000
                 0x00000000000001bd 0x00000000000001bd  R E    0x1000
  LOAD           0x0000000000002000 0x0000000000002000 0x0000000000002000
                 0x00000000000001c0 0x00000000000001c0  R      0x1000
  LOAD           0x0000000000002dd0 0x0000000000003dd0 0x0000000000003dd0
                 0x0000000000000254 0x0000000000000258  RW     0x1000
  DYNAMIC        0x0000000000002de0 0x0000000000003de0 0x0000000000003de0
                 0x00000000000001e0 0x00000000000001e0  RW     0x8
  NOTE           0x0000000000000388 0x0000000000000388 0x0000000000000388
                 0x0000000000000024 0x0000000000000024  R      0x4
  NOTE           0x0000000000002160 0x0000000000002160 0x0000000000002160
                 0x0000000000000040 0x0000000000000040  R      0x8
  NOTE           0x00000000000021a0 0x00000000000021a0 0x00000000000021a0
                 0x0000000000000020 0x0000000000000020  R      0x4
  GNU_PROPERTY   0x0000000000002160 0x0000000000002160 0x0000000000002160
                 0x0000000000000040 0x0000000000000040  R      0x8
  GNU_EH_FRAME   0x0000000000002034 0x0000000000002034 0x0000000000002034
                 0x0000000000000024 0x0000000000000024  R      0x4
  GNU_SFRAME     0x00000000000020d8 0x00000000000020d8 0x00000000000020d8
                 0x0000000000000088 0x0000000000000088  R      0x8
  GNU_STACK      0x0000000000000000 0x0000000000000000 0x0000000000000000
                 0x0000000000000000 0x0000000000000000  RW     0x10
  GNU_RELRO      0x0000000000002dd0 0x0000000000003dd0 0x0000000000003dd0
                 0x0000000000000230 0x0000000000000230  R      0x1

 Section to Segment mapping:
  段节...
   00     
   01     .interp 
   02     .note.gnu.build-id .interp .gnu.hash .dynsym .dynstr .gnu.version .gnu.version_r .rela.dyn .rela.plt 
   03     .init .plt .text .fini 
   04     .rodata .eh_frame_hdr .eh_frame .sframe .note.gnu.property .note.ABI-tag 
   05     .init_array .fini_array .dynamic .got .got.plt .data .bss 
   06     .dynamic 
   07     .note.gnu.build-id 
   08     .note.gnu.property 
   09     .note.ABI-tag 
   10     .note.gnu.property 
   11     .eh_frame_hdr 
   12     .sframe 
   13     
   14     .init_array .fini_array .dynamic .got
```

各列含义如下

- `Type`: 定义该段在操作系统加载程序或动态链接器中的角色
- `Offset`: 该段在磁盘文件中的起始偏移 (以字节为单位的偏移量)
- `VirtAddr`: 该段加载后所处的虚拟内存地址 (对于地址无关可执行文件，这些地址是相对于一个随机 ASLR 基址的偏移量)
- `PhysAddr`: 物理内存地址 (在 Linux 等使用虚拟内存的现代操作系统中，该字段会被忽略，因此它只是 `VirtAddr` 的镜像)

##### 节与段的区别

| 对比项 | 节 (Section) | 段 (Segment) |
| --- | --- | --- |
| 英文名称 | Section | Segment (Program Header) |
| 对应表 | 节头表 (Section Header Table) | 程序头表 (Program Header Table) |
| 面向对象 | 链接与调试 | 运行与加载 |
| 使用者 | 链接器 (ld)、调试器、`objdump` | 操作系统加载器、动态链接器 |
| 划分粒度 | 细，按用途划分 | 粗，按内存属性划分 |
| 数量 | 多，如 `.text`、`.data`、`.rodata`、`.bss` | 少，如 `LOAD`、`DYNAMIC`、`INTERP`、`NOTE` |
| 权限属性 | 无 | 有 R / W / E 权限 |
| 地址信息 | 主要关注文件内偏移 | 需要映射到虚拟地址 |
| 相互关系 | 多个节组成一个段 | 一个段包含多个节 |
| 查看命令 | `readelf --sections`、`objdump -h` | `readelf --segments`、`objdump -p` |

简单来说，**节是给链接器和调试器看的，段是给操作系统看的**：链接阶段以节为单位组织代码和数据，运行时再由操作系统把这些节打包成若干段映射到内存

一个程序完整的加载流程如下

1. 内核读取 `LOAD` 段：将机器码 (`R E`) 和数据 (`RW`) 映射到内存
2. 内核读取 `INTERP` 段：启动动态链接器 (如 `/lib64/ld-linux-x86-64.so.2`)
3. 动态链接器读取 `.dynsym` 动态符号表：找到外部函数 (如 `printf`) 并完成链接
4. CPU 跳转到程序入口点：开始执行程序

### objdump

#### 详细查看每一节内容

使用 `-s` 选项可以查看每个节的详细内容

```bash
$ objdump -s bin
Contents of section .note.gnu.build-id:
 0388 04000000 14000000 03000000 474e5500  ............GNU.
 0398 0fa8d5d5 23bb3914 ca68a214 93906a8a  ....#.9..h....j.
 03a8 4470c930                             Dp.0            
Contents of section .interp:
 03ac 2f6c6962 36342f6c 642d6c69 6e75782d  /lib64/ld-linux-
 03bc 7838362d 36342e73 6f2e3200           x86-64.so.2.    
Contents of section .gnu.hash:
 03c8 01000000 01000000 01000000 00000000  ................
 03d8 00000000 00000000 00000000           ............    
Contents of section .dynsym:
 03e8 00000000 00000000 00000000 00000000  ................
 03f8 00000000 00000000 06000000 12000000  ................
 0408 00000000 00000000 00000000 00000000  ................
 0418 4f000000 20000000 00000000 00000000  O... ...........
 0428 00000000 00000000 01000000 12000000  ................
 0438 00000000 00000000 00000000 00000000  ................
 0448 27000000 12000000 00000000 00000000  '...............
 0458 00000000 00000000 6b000000 20000000  ........k... ...
 0468 00000000 00000000 00000000 00000000  ................
 0478 7a000000 20000000 00000000 00000000  z... ...........
 0488 00000000 00000000 18000000 22000000  ............"...
 0498 00000000 00000000 00000000 00000000  ................
Contents of section .dynstr:
 04a8 00707574 73005f5f 6c696263 5f737461  .puts.__libc_sta
 04b8 72745f6d 61696e00 5f5f6378 615f6669  rt_main.__cxa_fi
 04c8 6e616c69 7a650073 7472636d 70006c69  nalize.strcmp.li
 04d8 62632e73 6f2e3600 474c4942 435f322e  bc.so.6.GLIBC_2.
 04e8 322e3500 474c4942 435f322e 3334005f  2.5.GLIBC_2.34._
 04f8 49544d5f 64657265 67697374 6572544d  ITM_deregisterTM
 0508 436c6f6e 65546162 6c65005f 5f676d6f  CloneTable.__gmo
 0518 6e5f7374 6172745f 5f005f49 544d5f72  n_start__._ITM_r
 0528 65676973 74657254 4d436c6f 6e655461  egisterTMCloneTa
 0538 626c6500                             ble.            
Contents of section .gnu.version:
 053c 00000200 00000300 03000000 00000300  ................

......
```

#### 反汇编

使用 `-d` 选项可以反汇编每个节中的代码

```bash
$ objdump -d bin
bin：     文件格式 elf64-x86-64


Disassembly of section .init:

0000000000001000 <_init>:
    1000:       f3 0f 1e fa             endbr64
    1004:       48 83 ec 08             sub    $0x8,%rsp
    1008:       48 8b 05 c1 2f 00 00    mov    0x2fc1(%rip),%rax        # 3fd0 <__gmon_start__>
    100f:       48 85 c0                test   %rax,%rax
    1012:       74 02                   je     1016 <_init+0x16>
    1014:       ff d0                   call   *%rax
    1016:       48 83 c4 08             add    $0x8,%rsp
    101a:       c3                      ret

Disassembly of section .plt:

0000000000001020 <puts@plt-0x10>:
    1020:       ff 35 ca 2f 00 00       push   0x2fca(%rip)        # 3ff0 <_GLOBAL_OFFSET_TABLE_+0x8>
    1026:       ff 25 cc 2f 00 00       jmp    *0x2fcc(%rip)        # 3ff8 <_GLOBAL_OFFSET_TABLE_+0x10>
    102c:       0f 1f 40 00             nopl   0x0(%rax)

0000000000001030 <puts@plt>:
    1030:       ff 25 ca 2f 00 00       jmp    *0x2fca(%rip)        # 4000 <puts@GLIBC_2.2.5>
    1036:       68 00 00 00 00          push   $0x0
    103b:       e9 e0 ff ff ff          jmp    1020 <_init+0x20>

0000000000001040 <strcmp@plt>:
    1040:       ff 25 c2 2f 00 00       jmp    *0x2fc2(%rip)        # 4008 <strcmp@GLIBC_2.2.5>
    1046:       68 01 00 00 00          push   $0x1
    104b:       e9 d0 ff ff ff          jmp    1020 <_init+0x20>

......
```

通常在遇到编译器 BUG，或程序优化后行为不符合预期时，就需要借助反汇编来查看代码的实际执行流程

### strip

`strip` 命令用于移除二进制文件中的符号表

```bash
$ strip -s bin
```

此时再次尝试读取符号表

```bash
$ readelf --symbols bin
Symbol table '.dynsym' contains 8 entries:
   Num:    Value          Size Type    Bind   Vis      Ndx Name
     0: 0000000000000000     0 NOTYPE  LOCAL  DEFAULT  UND 
     1: 0000000000000000     0 FUNC    GLOBAL DEFAULT  UND _[...]@GLIBC_2.34 (2)
     2: 0000000000000000     0 NOTYPE  WEAK   DEFAULT  UND _ITM_deregisterT[...]
     3: 0000000000000000     0 FUNC    GLOBAL DEFAULT  UND puts@GLIBC_2.2.5 (3)
     4: 0000000000000000     0 FUNC    GLOBAL DEFAULT  UND [...]@GLIBC_2.2.5 (3)
     5: 0000000000000000     0 NOTYPE  WEAK   DEFAULT  UND __gmon_start__
     6: 0000000000000000     0 NOTYPE  WEAK   DEFAULT  UND _ITM_registerTMC[...]
     7: 0000000000000000     0 FUNC    WEAK   DEFAULT  UND [...]@GLIBC_2.2.5 (3)
```

可以发现静态符号表已被移除，只保留了动态符号表