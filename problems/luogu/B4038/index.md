---
oj: "luogu"
problem_id: "B4038"
title: "[GESP202409 三级] 平衡序列"
description: "总和预计算 + 单遍累加前缀和等价判定左右平衡"
difficulty: "普及-"
date: 2026-12-19 09:42
updated: 2026-12-19 09:53
toc: true
tags: ["前缀和", "枚举", "数组"]
favorite: false
favorite_reason: ""
categories: []
showAtRbook: []
rbookLinks: []
pre: []
common: []
recommend: []
source: https://www.luogu.com.cn/problem/B4038
---

[[TOC]]

## 形式化题目

给定 $t$ 组询问。每组询问包含一个长度为 $n$ 的正整数序列 $a_1, a_2, \dots, a_n$，判断是否存在下标 $i$（$1 \leqslant i < n$）使得：

$$\sum_{j=1}^{i} a_j = \sum_{j=i+1}^{n} a_j$$

存在则输出 `Yes`，否则输出 `No`。

## 正解

!!! info 先求出整个序列的总和 `total_sum`，再从左到右累加前缀和 `left_sum`，用 `total_sum - left_sum` 直接得到右侧后缀和并判断是否相等。
如果对每个分割位置 $i$ 都重新把左右两边求和，单组需要 $O(n^2)$ 次加法，在 $t \leqslant 100$、$n \leqslant 10000$ 时会超时。而任意位置右侧元素的总和就等于“总和减去左侧前缀和”，因此只需两遍线性扫描即可在 $O(n)$ 时间内判断完毕。
!!!

### 思路

对于一个长度为 $n$ 的序列，如果把分割线放在第 $i$ 个数后面（$1 \leqslant i < n$），整个序列的总和 `total_sum` 就被分成两部分：

- 左侧和 `left_sum` $= a_1 + a_2 + \dots + a_i$；
- 右侧和 `right_sum` $= a_{i+1} + \dots + a_n =$ `total_sum - left_sum`。

在编写程序时，按以下顺序处理每组数据：

1. **读入并求总和**：把序列读入 `a[1..n]`，顺便累加得到整个序列的总和 `total_sum`。
2. **枚举分割位置**：令 `left_sum = 0`，让分割点 `i` 从 $1$ 遍历到 $n - 1$（注意不能取到 $n$，因为题目要求 $1 \leqslant i < n$，右侧至少得留一个数；当 $n = 1$ 时循环不会执行，直接输出 `No`）。每一步先执行 `left_sum += a[i]`，算出 `right_sum = total_sum - left_sum`。
3. **判断平衡**：只要存在某个 `i` 满足 `left_sum == right_sum`，就标记 `found = true` 并提前 `break`；根据 `found` 输出 `Yes` 或 `No`。

注意这里不要写成判断 `left_sum == total_sum / 2`，因为整数除法会把奇数总和向下取整（例如总和为 $7$ 时 `7 / 2 = 3`，容易产生误判）；直接比较 `left_sum == total_sum - left_sum`（或 `left_sum * 2 == total_sum`）没有任何整除截断问题。

### 代码

@include-code(./main.cpp, cpp)

### 复杂度

- 时间复杂度：$O(n)$ 处理单组数据，总时间复杂度为 $O(\sum n)$。在 $t \leqslant 100$、$n \leqslant 10000$ 时总运算量约 $10^6$，远优于枚举左右求和的 $O(n^2)$ 做法。
- 空间复杂度：$O(n)$，用于存储单组序列的元素。

## 总结

判断序列是否存在“左侧和等于右侧和”的分割点时，利用总和把后缀和表示成 `total_sum - left_sum`，可以把二重循环求和降成一次线性累加；判定两数相等时避免直接对总和除以 $2$，能顺带规避奇数总和引发的整数截断错误。
