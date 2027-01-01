# MiniAccel Lab

用 C 写一个能把整数数组分给多颗模拟芯片求和的小程序。应用层调用 `accel_sum(data, count)`。当前版本按顺序执行，每颗模拟芯片有独立的累加器。

**从这里继续**　[串行源码](src/new_multiaccel.c) · [评审 #2](https://github.com/wuyhyh/miniaccel-lab/issues/2) · [pthread 实验 #3](https://github.com/wuyhyh/miniaccel-lab/issues/3)

## 从哪里开始

| 文件 | 用途 | 什么时候修改 |
|---|---|---|
| [`include/accel.h`](include/accel.h) | `accel_sum` 的对外接口 | 修改函数参数或返回值时 |
| [`src/new_multiaccel.c`](src/new_multiaccel.c) | 分块、模拟芯片及串行求和 | 学习或改进求和逻辑时 |
| [`examples/new_multiaccel_demo.c`](examples/new_multiaccel_demo.c) | 最小运行示例，打印 `36` | 想试一组具体输入时 |
| [`tests/serial_cases.c`](tests/serial_cases.c) | 长度、芯片数和大整数的回归检查 | 发现边界条件或修复错误时 |
| [`src/thread_test.c`](src/thread_test.c) | 独立的 pthread 练习 | 学习线程创建和等待时 |
| [`src/parallel_multiaccel.c`](src/parallel_multiaccel.c) | 尚未实现的并行草稿 | 开始并行实验时 |

一次小迭代可以按这个顺序：在 `src/new_multiaccel.c` 修改一处逻辑，运行 `new_multiaccel` 看示例结果，再运行 `sh tests/check_serial.sh` 检查多种输入。发现错误时，先在 `tests/serial_cases.c` 加上能复现它的输入。`CHIP_COUNT` 默认是 3；测试分别用 3 和 5 构建同一份实现。

## 运行

在 Linux 或 WSL 进入仓库根目录。只需要 C11 编译器和常用 shell 工具。

```sh
cmake -S . -B build
cmake --build build --target new_multiaccel
./build/new_multiaccel
sh tests/check_serial.sh
```

示例输出为 `36`。测试脚本在临时目录中分别构建 3 颗和 5 颗芯片的版本，核对各长度下的求和结果。也可以运行 `ctest --test-dir build --output-on-failure`。

CLion 中打开仓库根目录，等待 CMake 加载，选择 **`new_multiaccel` CMake 配置**运行。`src/new_multiaccel.c` 是实现文件，没有 `main`，所以不要用 CLion 的 **Compile and run single file** 配置运行它。`thread_test` 是独立的线程练习。并行草稿默认不构建；要编译它，在 CMake 选项中设 `BUILD_PARALLEL_DRAFT=ON`，但其中的 `accel_sum` 仍待实现。`history/` 中保存早期手写版本，不参与构建。

如需不用 CMake 编译示例，运行：

```sh
cc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -g -O0 -Iinclude \
  src/new_multiaccel.c examples/new_multiaccel_demo.c -o new_multiaccel
./new_multiaccel
```

## 看懂一次分块

8 个数交给 3 颗芯片。每颗先分到 2 个，余下 2 个分别交给编号 0、1 的芯片。只传递原数组的起始地址和长度。

| Chip | 起始下标 | 长度 | 输入 | 局部和 |
|---:|---:|---:|---|---:|
| 0 | 0 | 3 | 1, 2, 3 | 6 |
| 1 | 3 | 3 | 4, 5, 6 | 15 |
| 2 | 6 | 2 | 7, 8 | 15 |

## 版本与评审

| 阶段 | 代码 | 评审 |
|---|---|---|
| 01 单芯片 | [求和草稿](history/01-single-chip.c.txt) | [返回值位宽 #1](https://github.com/wuyhyh/miniaccel-lab/issues/1) |
| 02 多芯片 | [数据分解草稿](history/02-decomposition.c.txt) | [元素归属 #1](https://github.com/wuyhyh/miniaccel-lab/issues/1) |
| 03 串行实现 | [new_multiaccel.c](src/new_multiaccel.c) | [测试与边界条件 #2](https://github.com/wuyhyh/miniaccel-lab/issues/2) |
| 04 并行设计 | [任务结构体](https://github.com/wuyhyh/miniaccel-lab/blob/feat/pthread-reduction/history/04-task.c.txt) | [待实现 #3](https://github.com/wuyhyh/miniaccel-lab/issues/3) |

前两份草稿保留了当时的编译错误，未纳入构建。初始提交按练习顺序整理，评审记录与回归脚本由 AI 辅助编写。这里的程序模拟设备状态，运行时间不代表真实硬件性能。

## 如何记录后续实验

每个独立实验开一个 Issue，写下问题和验证办法。同一实验的多次改动放在同一条分支，每次有可比较的结果就提交一次并推送。评审意见在对应 Issue 下追加，附提交链接、复现步骤和结论。通过验收后再合并到 `master`。
