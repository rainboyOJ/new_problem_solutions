---
oj: "luogu"
problem_id: "P1182"
title: "数列分段 Section II"
description: "二分最大段和，用从左到右尽量装满当前段的贪心检查最少段数。"
difficulty: "普及"
date: 2026-06-22 20:57
updated: 2026-10-07 10:45
toc: true
tags: ["二分答案", "贪心", "python"]
categories: []
showAtRbook: ["rbook1:binary_search_ans"]
pre: []
common:
  - oj: "OpenJ_Bailian"
    problem_id: "4135"
    reason: "同为二分最大段和+贪心分段判定：4135 按月度上限分段计数，P1182 按段和上限分段计数，check 结构可互相套用。"
recommend: []
source: https://www.luogu.com.cn/problem/P1182
---

[[TOC]]

### 题意

给定一个正整数序列，要把它分成 `M` 段，每段连续。

要求最小化所有段中最大的段和。

### 思路

先看一个可以直接验证想法的朴素解：

@include-code(./brute.cpp, cpp)

暴力 DP 可以枚举分段点，但数据范围更适合二分答案。

设答案上限为 `limit`。我们只需要判断：能否把序列分成不超过 `M` 段，并且每段和都不超过 `limit`。

检查方法很简单：从左到右扫描，当前段能放就继续放；如果再放会超过 `limit`，就新开一段。

这样得到的是在 `limit` 限制下的最少段数。如果最少段数不超过 `M`，说明 `limit` 可行；否则不可行。

可行性随 `limit` 增大而单调变好，所以可以二分最小可行值。

### Python 知识

- `left = max(numbers)`、`right = sum(numbers)` 直接给出答案的紧二分边界。
- 判定函数按值遍历列表，用 `current_sum` 和 `segments` 表达当前段与已用段数。
- 正整数保证“当前段尽量装满”能得到固定上限下的最少段数。
- `/home/rainboy/mycode/hugo-blog/content/program_language/python/generator_expression.md`：聚合函数与可迭代对象的使用边界。
- `/home/rainboy/mycode/hugo-blog/content/program_language/python/oj_input_output_cheatsheet.md`：大量整数 token 读取。

### 代码

@include-code(./main.cpp, cpp)

C++ 闭区间记账法（对应 [二分记账法与二分答案](https://rbook.roj.ac.cn/recursion/binary_search_ans/)）：在真实闭区间 `[max_a, sum]` 上用 `while (l <= r)` 随手记账求最小可行最大段和。

@include-code(./main-bs2.cpp, cpp)

Python 教学版本：

### Python 代码

@include-code(./main.py, python)


### 复杂度

每次检查为 $O(n)$，二分答案范围，总时间复杂度为：

```text
O(n log sum)
```

空间复杂度为 $O(n)$。

### 总结

本题是典型的“最大值最小”二分答案。

关键是固定答案后用贪心检查最少段数：每段尽量往右扩展，不会让后面更难分，因此这个检查是正确的。
