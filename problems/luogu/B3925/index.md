---
oj: "luogu"
problem_id: "B3925"
title: "[GESP202312 三级] 小猫分鱼"
description: "逆向递推还原分鱼状态 + 枚举末位份额与整除剪枝"
difficulty: "普及-"
date: 2026-12-19 09:42
updated: 2026-12-19 09:53
toc: true
tags: ["枚举", "模拟", "数学"]
favorite: false
favorite_reason: ""
categories: []
showAtRbook: []
rbookLinks: []
pre: []
common: []
recommend: []
source: https://www.luogu.com.cn/problem/B3925
---

[[TOC]]

## 形式化题目

给定整数 $N$ 和余数 $rem$（$0 < N < 10$，$0 \leqslant rem < N$，原题将 $rem$ 记作 $i$）。构造正整数序列 $x_1, x_2, \dots, x_N$ 满足：对每个 $t = 1, 2, \dots, N$，存在正整数 $k_t \geqslant 1$ 使得 $x_t = k_t N + rem$，且对所有 $1 \leqslant t < N$ 有 $x_{t+1} = (N - 1) k_t$。求满足条件的最小初始整数 $x_1$。

## 正解

!!! info 从小到大枚举最后一步每份的数量，逆向还原每一步的总数并用整除条件验证。
如果正向枚举最初的总数 $x_1$，合法解可能高达上亿，逐个尝试会超时。反过来，最后一次分配后每份至少有 $1$ 个，因此只需要从小到大枚举最后一次的份额 `last_share`，就能唯一确定末尾状态并一步步逆推出前面每一步的总数；一旦中间出现不能被 $N - 1$ 整除的情况就立刻剪枝跳过。
!!!

### 思路

顺着过程算会遇到“不知道一开始一共有多少条鱼，需要尝试到几亿”的困难。如果换个方向，**从最后一只小猫倒推回来**，问题会清楚很多：

1. 设最后第 $N$ 只小猫拿走的那一份有 `last_share` 条鱼。为了保证每只小猫都吃到鱼，必须有 $\text{last\_share} \geqslant 1$。
2. 那么第 $N$ 只小猫开始分鱼之前，堆里一共剩下 $\text{fish} = \text{last\_share} \times N + \text{rem}$ 条鱼。
3. 接着从第 $N - 1$ 只倒推到第 $1$ 只小猫：某只小猫分完并拿走 $1$ 份、扔掉 $\text{rem}$ 条后，留给下一只小猫的正好是剩下的 $N - 1$ 份，也就是当前的 `fish`。所以：
   - 当前的 `fish` 必须能被 $N - 1$ 整除；如果 `fish % (n - 1) != 0`，说明当前枚举的 `last_share` 不合法，直接退出内层循环尝试下一个值。
   - 若能整除，说明那只小猫拿走的每份是 $\frac{\text{fish}}{N - 1}$ 条（当 $N \geqslant 2$ 且 $\text{last\_share} \geqslant 1$ 时必然 $\geqslant 1$），分鱼前的总数为 $\text{fish} \leftarrow \frac{\text{fish}}{N - 1} \times N + \text{rem}$。

因为最后剩余的份额越大，倒推出来的初始鱼数也严格越大，所以**从小到大枚举 `last_share`，第一个全程通过整除检验的解就是最小的初始鱼数**。注意 $N = 9$ 时答案可达 $3.87 \times 10^8$ 以上，计算过程中使用 `long long` 防止乘法溢出。

### 代码

@include-code(./main.cpp, cpp)

### 复杂度

- 时间复杂度：若枚举到合法解，至多只需验证 $(N - 1)^{N - 1}$ 个 `last_share`；由于大部分不合法的 `last_share` 在倒推第 $1$ 步或第 $2$ 步就会因不能整除而立即终止，平均每次尝试只执行 $O(1)$ 步。当 $N = 9$ 时 $(N - 1)^{N - 1} = 8^8 \approx 1.67 \times 10^7$，实际运行耗时百毫秒左右。
- 空间复杂度：$O(1)$，只使用常量级变量。

## 总结

遇到“多步按比例拆分且答案规模很大”的逆推题时，若正向枚举答案值域过大，可以尝试从终态的最小正整数参数出发逆向递推：当状态转移单调且每步存在整除约束时，尽早终止不满足整除的分支，就能以很小的常数找到最小解。
