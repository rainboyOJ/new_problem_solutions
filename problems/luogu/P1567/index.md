---
oj: "luogu"
problem_id: "P1567"
title: "统计天数"
description: "单遍顺序扫描 + 连续严格递增长度状态维护"
difficulty: "入门"
date: 2026-12-19 09:42
updated: 2026-12-19 09:53
toc: true
tags: ["模拟", "入门"]
favorite: false
favorite_reason: ""
categories: []
showAtRbook: []
rbookLinks: []
pre: []
common: []
recommend: []
source: https://www.luogu.com.cn/problem/P1567
---

[[TOC]]

## 形式化题目

给定长度为 $N$ 的整数序列 $a_1, a_2, \dots, a_N$（原题记为连续 $N$ 天的最高气温）。求最长的连续子段 $a_l, a_{l+1}, \dots, a_r$（$1 \leqslant l \leqslant r \leqslant N$）的长度 $r - l + 1$，使得对所有 $l \leqslant k < r$ 都满足严格递增 $a_k < a_{k+1}$。

## 正解

!!! info 顺序读入每一天的值，维护“以当前天结尾的最长连续上升天数”并随时更新最大值。
由于连续上升段是否能延续只取决于当前天和前一天的大小关系，无需保存整个数组。如果今天严格大于昨天，就把当前连续长度加 $1$；否则上升中断，把当前连续长度重置为 $1$，并取所有位置的连续长度最大值。
!!!

### 思路

先想一个最关键的边界：哪怕序列完全不上升（例如每天都在降温），单独这一天本身也算长度 $1$ 的连续上升段，所以当 $N = 1$ 或全递减时，答案至少是 $1$。

从左到右读入数据，只需记住前一天的值 `prev_temp` 以及两个长度变量：

- `cur_len`：以当前这一天作为结尾的连续严格上升天数；
- `max_len`：已经出现过的最大连续上升天数。

先读入第 $1$ 天的值赋给 `prev_temp`，并把 `cur_len` 和 `max_len` 都初始化为 $1$。之后从第 $2$ 天到第 $N$ 天，每读入一个 `cur_temp`：

- 若 `cur_temp > prev_temp`（注意是严格大于，相等时不算上升），则 `cur_len++`；
- 否则连续上升在此处断开，令 `cur_len = 1`（从今天重新开始算 $1$ 天）；
- 每次都用 `cur_len` 更新 `max_len`，并把 `prev_temp` 更新为 `cur_temp`。

由于 $N$ 最大达到 $10^6$，读入量较大，加上 `ios::sync_with_stdio(false); cin.tie(nullptr);` 可以避免 `cin` 读入过慢。

### 代码

@include-code(./main.cpp, cpp)

### 复杂度

- 时间复杂度：$O(N)$，只顺序扫描一次输入数据。
- 空间复杂度：$O(1)$，不需要开长度为 $10^6$ 的数组保存所有气温。

## 总结

求“满足相邻元素关系的最长连续子段”时，只需要维护“以当前元素结尾的最长合法长度”和“历史最大长度”两个滚动状态，即可一边读入一边更新，把空间降到 $O(1)$。
