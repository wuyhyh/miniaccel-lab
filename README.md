# MiniAccel Lab

用 C 写一个能把整数数组分给多颗模拟芯片求和的小程序。应用层始终调用 `accel_sum(data, count)`。当前版本按顺序执行，芯片由独立的累加器模拟。

**从这里继续**　[串行源码](src/new_multiaccel.c) · [评审 #2](https://github.com/wuyhyh/miniaccel-lab/issues/2) · [pthread 实验 #3](https://github.com/wuyhyh/miniaccel-lab/issues/3)

## 运行

在 Linux 或 WSL 进入仓库根目录。只需要 C11 编译器和常用 shell 工具。

```sh
cc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -g -O0 src/new_multiaccel.c -o new_multiaccel
./new_multiaccel
sh tests/check_serial.sh
```

示例输出为 `36`。测试脚本在临时目录中分别构建 3 颗和 5 颗芯片的版本，核对各长度下的求和结果。CLion 可以直接打开根目录的 CMakeLists.txt。

CLion 中分别选择 `new_multiaccel`、`thread_test` 或 `parallel_multiaccel` 运行。后两者是独立的线程练习；`parallel_multiaccel` 的计算部分仍待实现。`history/local-sum.c.txt` 和 `history/local-sum-multichip.c.txt` 保存了本地较早的手写版本，不参与构建。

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
