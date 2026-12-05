---
oj: "luogu"
problem_id: "P2440"
title: "木材加工"
description: "二分木材长度，统计总共能切出的段数是否至少达到 k。"
difficulty: "普及-"
date: 2026-06-18 20:11
updated: 2026-10-02 18:55
toc: true
tags: ["二分答案", "python"]
categories: []
showAtRbook: ["rbook1:binary_search_ans"]
pre: []
common:
  - oj: "POJ"
    problem_id: "3122"
    reason: "同为二分长度/体积+切分计数判定：P2440 数木材段数，3122 数派的块数，check 都是 floor 聚合计数。"
  - oj: "noi_openjudge"
    problem_id: "ch0111-04"
    reason: "同型题：都是二分长度+可切段数计数判定（最大化可行段长），判定函数一致。"
  - oj: "luogu"
    problem_id: "P1873"
    reason: "同为最大化可行值的二分答案+线性聚合判定：P1873 求和判断木材达标，P2440 计数判断段数达标，check 可互相套用。"
recommend: []
source: https://www.luogu.com.cn/problem/P2440
---

[[TOC]]

### 题意

给出 $n$ 根原木和目标段数 $k$。
要求把每根原木切成若干段长度相同的整数木段，并且总段数不少于 $k$。
输出能切出的最大长度。

### 思路

先看一个可以直接验证想法的朴素解：

在小数据上，我们可以把段长 $l$ 从小到大往上试，只要它还可行就继续增大，直到第一次不可行。
前一个可行值就是答案。

@include-code(./brute.cpp, cpp)

这个朴素解的问题在于，段长的范围最大可以到 $10^8$，直接枚举会太慢。
但它已经把问题拆成了两个部分：

1. 固定一个段长 $l$，怎么判断它能不能切出足够多的木段；
2. 如何更快地找到最大的可行 $l$。

对固定的 $l$，每根木头能切出的段数就是 $floor(L_i / l)$。
把所有木头的贡献加起来，就能得到总段数。

因为段长越大，总段数越少，所以可行性具有单调性。
于是可以对段长二分，找到最大的可行值。

### Python 知识

- `sum(log // length for log in logs)` 用整除计算每根原木能贡献的段数，再直接聚合。
- 生成器不会创建“每根木头的段数”中间列表。
- 二分从 `0` 开始，因此即使 `1cm` 也切不出，答案仍能自然落在 `0`。
- `/home/rainboy/mycode/hugo-blog/content/program_language/python/generator_expression.md`：一次性聚合使用生成器。
- `/home/rainboy/mycode/hugo-blog/content/program_language/python/oj_input_output_cheatsheet.md`：纯整数 token 的快速读取。

### 代码

@include-code(./main.cpp, cpp)

C++ 闭区间记账法（对应 [二分记账法与二分答案](https://rbook.roj.ac.cn/recursion/binary_search_ans/)）：在闭区间 `[1, max_len]` 上用 `while (l <= r)` 随手记账求最大合法切割长度，无解时保持初值 `0`。

@include-code(./main-bs2.cpp, cpp)

Python 教学版本：

### Python 代码

@include-code(./main.py, python)


### 复杂度

`check(len)` 需要扫描所有木头，复杂度是 $O(n)$。
二分段长需要 $O(log max(L_i))$ 次检查。

所以总时间复杂度是 $O(n log max(L_i))$，空间复杂度是 $O(n)$。

### 总结

这题是标准的“二分答案”。
关键在于把“能不能切出至少 $k$ 段”写成一个单调判断函数，然后对段长二分。

### 一图流解析

这张图把本题的建模、关键转移、实现检查和训练方法压缩到一页，适合读完正文后复盘。

![一图流解析](./one-page-explainer.png)
