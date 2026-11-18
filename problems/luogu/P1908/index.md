---
oj: "luogu"
problem_id: "P1908"
title: "逆序对"
description: "把逆序对看成二维偏序，从左到右扫描并用 Fenwick 加速值域桶统计。"
difficulty: "普及"
date: 2026-07-16 18:28
updated: 2026-11-18 15:29
toc: true
tags: ["二维偏序", "树状数组", "离散化", "逆序对", "python"]
categories: []
showAtRbook:
  - "rbook1:bit_inversion"
pre:
  - oj: "roj"
    problem_id: "1547"
    reason: "B 的 main.py/main-fenwick.cpp 直接复用 A 教的 lowbit 链模板（查询 i-=lowbit 拆前缀、修改 i+=lowbit 上跳），只把 tree 的语义从区间和换成效值域桶的出现次数，再叠加 A 未教的离散化与二维偏序扫描。"
  - oj: "roj"
    problem_id: "1535"
    reason: "B 的 main.py 直接复用 A 教的 i-=lowbit 前缀和与 i+=lowbit 单点加，把 A 的区间和树状数组换成语义为计数的值域桶，再叠加 A 未教的离散化与二维偏序统计。"
recommend: []
source: https://www.luogu.com.cn/problem/P1908
common:
  - oj: "luogu"
    problem_id: "P3372"
    reason: "同型/平行题（M4 自 pre 移入）：原 reason 写「权值线段树单点加+区间查计数用法，骨架同 P3372」——「同」是 common（同型/平行）语汇，不是 pre。且 P1908 逆序对通常先于线段树教学。移出 pre，应登记为 common。"
---

[[TOC]]

## 形式化题目

给定长度为 $n$ 的序列 $a_1 \dots a_n$，统计满足 $i < j$ 且 $a_i > a_j$ 的下标对 $(i,j)$ 数量。

## 思路

先看一个可以直接验证定义的朴素解：

@include-code(./brute.cpp, cpp)

暴力枚举所有下标对 $(i,j)$，检查是否满足 $i < j$ 且 $a_i > a_j$。这个做法是 $O(n^2)$，当 $n$ 很大时无法通过。

**逆序对为什么是二维偏序？**

把每个元素 $a_i$ 看成一个二维点：

```text
点 i = (位置 i, 数值 a_i)
```

一个逆序对 $(i,j)$ 要同时满足两个方向相反的条件：

```text
i < j       位置维度：i 在 j 左边
a_i > a_j   数值维度：a_i 比 a_j 大
```

也就是说，我们不是只在一条线上比较，而是在两个维度上同时比较。这就是最基础的二维偏序：一维要求“小于”，另一维要求“大于”。

用序列 `[5,4,2,6,3,1]` 里的前几个点看一下：

```text
下标 i:      1   2   3   4   5   6
数值 a_i:    5   4   2   6   3   1

点:        (1,5) (2,4) (3,2) (4,6) (5,3) (6,1)
```

如果当前点是 `(5,3)`，它能和左边哪些点形成逆序对？需要找左边已经出现过、数值大于 `3` 的点：

```text
左边点:    (1,5) (2,4) (3,2) (4,6)
数值>3:       ✓     ✓     ×     ✓

贡献逆序对: (1,5), (2,5), (4,5)  共 3 个
```

所以扫描到当前位置时，问题变成：**前面已经出现的数中，有多少个比当前值大？**

**桶维护：记录前面出现过的值**

最直接的想法是开一个桶 `bucket[v]`，表示数值排名为 `v` 的元素在左边出现过几次。扫描到当前排名 `rank` 时：

```text
比当前值大的数量 = bucket[rank+1] + bucket[rank+2] + ... + bucket[K]
```

这里 $K$ 是不同数值的个数。统计完之后，再把当前值加入桶：

```text
bucket[rank]++
```

这张图展示桶的含义：

```text
值排名:       1   2   3   4   5   6
实际值:       1   2   3   4   5   6
bucket:      0   1   0   1   1   1

当前值 rank = 3
要数 rank > 3 的桶：bucket[4] + bucket[5] + bucket[6] = 3
```

桶的想法很直观：每个值排名一个桶，桶里装“左边出现过多少次”。但普通桶的问题是，每次都要把 `rank+1..K` 扫一遍求和，单次 $O(n)$，总复杂度仍可能退化为 $O(n^2)$。

**Fenwick 加速桶：把区间求和压到 $O(\log n)$**

Fenwick 树可以理解成“带前缀和加速的桶”。它仍然维护每个排名出现了几次，只是把求和变快了：

```text
普通桶：
  bucket[rank]++              单点加 O(1)
  sum(bucket[1..rank])        前缀和 O(n)

Fenwick：
  add(rank, 1)                单点加 O(log n)
  prefix_sum(rank)            前缀和 O(log n)
```

扫描到当前值 `rank` 时，已经看过的元素个数记为 `seen`：

```text
prefix = 左边 <= 当前值 的数量 = BIT.prefix_sum(rank)
左边 > 当前值 的数量 = seen - prefix
```

相等的元素不能算逆序对，所以查询时用 `<= rank` 放进 `prefix`，再用 `seen - prefix` 得到严格大于当前值的个数。

**为什么要离散化？**

原值可能达到 $10^9$，不能直接开 `bucket[10^9]`。但比较大小只关心相对顺序，所以把所有不同的值排序后映射成连续排名：

```text
原值:     1   2   3   4   5   6
排名:     1   2   3   4   5   6

如果原值是: 10  100  1000000000
排名就是:   1    2        3
```

离散化后，Fenwick 的下标就是值的排名。整个过程就是：从左到右扫描位置维度，用 Fenwick 维护值维度的桶，从而统计二维偏序关系。

## Python 知识

- `sorted(set(values))` 同时完成去重和排序，是离散化的第一步。
- 字典推导式把原值映射为从 `1` 开始的排名，作为 Fenwick 下标。
- `iter(map(int, sys.stdin.buffer.read().split()))` 适合一次读入大量整数。
- `i & -i` 是 Fenwick 的 `lowbit`；查询时减去它，修改时加上它。

## 代码

本文主线解释 Fenwick 做法，对应 Python 代码：

@include-code(./main.py, python)

下面是同一思路的 C++ Fenwick 版本：

@include-code(./main-fenwick.cpp, cpp)

原有 C++ 归并排序版本仍保留在目录中。归并排序也是逆序对的经典解法，但它不是本文“二维偏序 → 桶 → Fenwick”这条主线：

@include-code(./main.cpp, cpp)

## 复杂度

离散化需要排序，时间 $O(n\log n)$；每个元素执行一次 Fenwick 查询和一次修改，都是 $O(\log n)$。总时间 $O(n\log n)$，空间 $O(n)$。

## 总结

逆序对是最基础的二维偏序：位置维度要求 $i<j$，数值维度要求 $a_i>a_j$。从左到右扫描时，位置维度已经由扫描顺序解决；剩下只需要维护“左边出现过哪些值”。普通桶能表达这个统计，但求区间和太慢；Fenwick 是桶的加速版，把每次统计压到 $O(\log n)$。
