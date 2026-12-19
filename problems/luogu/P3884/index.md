---
oj: "luogu"
problem_id: "P3884"
title: "[JLOI2009] 二叉树问题"
description: "有根树深度层宽桶统计 + 倍增LCA锚定折返点 + 树上距离叠加向根边数"
difficulty: "普及"
date: 2026-07-16 18:17
updated: 2026-12-16 20:29
toc: true
tags: ["二叉树", "倍增", "LCA", "BFS"]
favorite: false
favorite_reason: ""
categories: []
showAtRbook: []
rbookLinks: []
pre: []
common: []
recommend: []
source: https://www.luogu.com.cn/problem/P3884
---

[[TOC]]

## 形式化题目

给定一棵以 $1$ 号节点为根的 $n$ 个节点的有根树（每个节点至多有两个子节点），其中根节点深度为 $1$。记节点 $u$ 的深度为 $\text{dep}[u]$，深度为 $d$ 的节点个数为 $c_d$，并指定查询节点对 $(x, y)$。

需要依次求三个量：

1. 树的最大深度：$\max_{1 \leqslant u \leqslant n} \text{dep}[u]$。
2. 树的最大宽度：$\max_{d \geqslant 1} c_d$，即节点数最多的那一层的节点个数。
3. 从 $x$ 到 $y$ 的带权有向路径长度：沿唯一简单路径从 $x$ 走到 $y$ 时，每经过一条向根方向（从子节点到父节点）的边记代价 $2$，每经过一条向叶方向（从父节点到子节点）的边记代价 $1$，求总代价。

## 解法总览

下表从核心观察、复杂度与适用场景对比本题的两种独立做法：

| 解法 | 核心观察 | 复杂度 | 适用场景 | 对应代码 |
| --- | --- | --- | --- | --- |
| 解法一：倍增 LCA 与树上距离公式 | 一次 DFS 填出深度与倍增表，用 `lca` 与 `dist` 把路径拆成总边数与向根边数之和 | 时间 $O(n \log n)$，空间 $O(n \log n)$ | 正式主解，通用模板可直接迁移到多次询问或更大 $n$ | `main.cpp` |
| 解法二：BFS 层序与祖先集合 | BFS 求各点深度并用哈希集合记录 $x$ 的全部祖先，让 $y$ 逐层上跳命中 LCA | 时间 $O(n)$，空间 $O(n)$ | 仅适用于单次询问且 $n$ 较小的场景 | `main.py` |

推荐以 C++ 实现的**解法一（倍增 LCA 与树上距离公式，[main.cpp](./main.cpp)）**作为正式主解，套用通用倍增 LCA 模板直接支撑树上距离拆分且可扩展到更大规模；**解法二（BFS 层序与祖先集合，[main.py](./main.py)）**利用本题 $n \leqslant 100$ 的小数据约束，写法简短直观。

## 解法一：倍增 LCA 与树上距离公式

### 思路

!!! info 一次 DFS 算出深度与倍增表，再用 `dist(x, y) + dist(x, lca(x, y))` 算出加权距离。
从根 $1$ 出发做一次 DFS 同步算出每个点的深度 `dep[u]` 和 $2^j$ 级倍增祖先 `up[u][j]`，并用桶 `cnt[d]` 统计每层点数直接得到最大深度与最大宽度。对于两点间的带权距离，设折返点 $w = \operatorname{lca}(x, y)$，路径恰好先从 $x$ 向上走到 $w$、再从 $w$ 向下走到 $y$；因此树上无向距离公式 $\operatorname{dist}(u, v) = \text{dep}[u] + \text{dep}[v] - 2\cdot\text{dep}[\operatorname{lca}(u, v)]$ 给出的 $\operatorname{dist}(x, y)$ 是总边数，再叠加一次上行边数 $\operatorname{dist}(x, w)$，即得向根边两倍、向叶边一倍的总代价。
!!!

整个算法按四个步骤配合完成：

1. 读入树边后用 `add_edge(u, v)` 建无向邻接表，并读入查询点对 $(x, y)$。
2. 调用 `build(n, 1)` 算出最大指数 `lg` 并执行一次 `dfs(1, 0)`，求出所有点的 `dep[u]` 与倍增祖先表 `up[u][0..lg]`。
3. 顺序扫描 $i = 1 \dots n$，统计层宽桶 `cnt[dep[i]]++`，同时取 `dep[i]` 的最大值作为树深、`cnt[dep[i]]` 的最大值作为树宽。
4. 求得折返点 $w = \operatorname{lca}(x, y)$ 后，计算 `dist(x, y) + dist(x, w)` 作为最终距离输出。

**为什么 $\operatorname{dist}(x, y) + \operatorname{dist}(x, w)$ 恰好是题目定义的距离。** 在任意有根树上，记无向树距离函数为

$$
\operatorname{dist}(u, v) = \text{dep}[u] + \text{dep}[v] - 2 \cdot \text{dep}[\operatorname{lca}(u, v)]
$$

这里 $\operatorname{dist}(u, v)$ 表示从 $u$ 到 $v$ 的唯一简单路径所包含的边数。从 $x$ 到 $y$ 的路径必然在 $w = \operatorname{lca}(x, y)$ 处折返：前一段 $x \to w$ 的每条边都在向根移动，共 $\text{dep}[x] - \text{dep}[w]$ 条；后一段 $w \to y$ 的每条边都在向叶移动，共 $\text{dep}[y] - \text{dep}[w]$ 条。因为 $w$ 本身就是 $x$ 的祖先（$\operatorname{lca}(x, w) = w$），代入上式可得 $\operatorname{dist}(x, w) = \text{dep}[x] - \text{dep}[w]$，于是

$$
2 \cdot (\text{向根边数}) + (\text{向叶边数}) = \bigl[(\text{向根边数}) + (\text{向叶边数})\bigr] + (\text{向根边数}) = \operatorname{dist}(x, y) + \operatorname{dist}(x, w)
$$

也就是说，用总边数 $\operatorname{dist}(x, y)$ 额外补加一遍上行段 $\operatorname{dist}(x, w)$，就把上行边的系数从 $1$ 抬到了 $2$，同时保留了下行边的系数 $1$。

以样例 1 为例（$n = 10$，查询 $x = 8, y = 6$），下图展示了这棵二叉树中折返点 $w = \operatorname{lca}(8, 6) = 1$ 把路径拆成上行段与下行段的过程：

```mermaid
flowchart TB
  n1["1 (dep=1, lca)"] --> n2["2 (dep=2)"]
  n1 --> n3["3 (dep=2)"]
  n2 --> n4["4 (dep=3)"]
  n2 --> n5["5 (dep=3)"]
  n3 --> n6["6 (dep=3, 终点 y)"]
  n3 --> n7["7 (dep=3)"]
  n5 --> n8["8 (dep=4, 起点 x)"]
  n5 --> n9["9 (dep=4)"]
  n6 --> n10["10 (dep=4)"]
  n8 -. "上行 3 条边（权重 x2）" .-> n1
  n1 -. "下行 2 条边（权重 x1）" .-> n6
```

图中最深层节点深度为 $4$（节点 $8, 9, 10$），第 $3$ 层拥有节点 $4, 5, 6, 7$ 共 $4$ 个点，因此宽度为 $4$；查询 $(8, 6)$ 时 $\operatorname{dist}(8, 6) = 4 + 3 - 2 \times 1 = 5$、$\operatorname{dist}(8, 1) = 4 + 1 - 2 \times 1 = 3$，总距离为 $5 + 3 = 8$。

**模板适配与边界处理。** 本题 $n \leqslant 100$，倍增模板只需开到 `maxn = 105` 与 `MAXLOG = 7`（$2^7 = 128 \geqslant 100$），并裁去不用的 `kth_ancestor`。当 $x$ 是 $y$ 的祖先（如 $x = 1, y = 6$）时，$w = x$，此时 $\operatorname{dist}(x, w) = 0$，只算下行段；当 $y$ 是 $x$ 的祖先时，$w = y$，公式退化为 $2\operatorname{dist}(x, y)$，只算上行段；当 $n = 1$ 且 $x = y = 1$ 时，`max_depth = 1`、`max_width = 1`、`ans_dist = 0`，同样正确。

### 代码

@include-code(./main.cpp, cpp)

### 复杂度

- 时间复杂度：建表 `build(n, 1)` 耗时 $O(n \log n)$，扫描深度与层宽耗时 $O(n)$，求 `lca` 与 `dist` 耗时 $O(\log n)$，总时间复杂度为 $O(n \log n)$。
- 空间复杂度：倍增表 `up` 占 $O(n \log n)$ 空间，邻接表与层宽桶占 $O(n)$ 空间，总空间复杂度为 $O(n \log n)$。

## 解法二：BFS 层序与祖先集合

### 思路

!!! info 利用 $n \leqslant 100$ 的小规模约束，用 BFS 求层深并借集合直接找 LCA。
由于树中点数不超过 $100$ 且仅询问一次距离，不需要预建倍增表。从根 $1$ 出发做一次 BFS 求出所有点的深度，同时用计数器直接统计每一层的节点数即可得到深度和宽度；求 LCA 时把 $x$ 到根路径上的所有祖先放进集合，再让 $y$ 沿父指针一步步向上跳，第一次落进集合的节点就是 $\operatorname{lca}(x, y)$。
!!!

解法步骤与题目约束匹配如下：

1. 读入父子边 $(u, v)$ 时记录每个点的孩子列表 `children[u]` 与父指针 `parent[v]`（题目保证 $u$ 是 $v$ 的父节点）。
2. 从根 `1` 运行 BFS 算出每个节点的 `depth`，并用 `Counter(depth[1:])` 统计每层出现次数，最大值即为最大宽度。
3. 从 `x` 出发沿 `parent` 向上收集全部祖先到集合 `ancestors`，再从 `y` 出发沿 `parent` 上移直到命中 `ancestors`，得到 `lca` 后按 $2(\text{depth}[x] - \text{depth}[\text{lca}]) + (\text{depth}[y] - \text{depth}[\text{lca}])$ 输出结果。

沿 `y` 的父指针上移时深度严格递减，因此首次命中的 `x` 的祖先必然深度最大，即为 $\operatorname{lca}(x, y)$；得到折返点后，由解法一的上下行拆分即可算出带权距离。

### 代码

@include-code(./main.py, python)

### 复杂度

- 时间复杂度：BFS 遍历、层宽计数与沿父指针上爬求 LCA 均只需访问每个节点至多一次，总时间复杂度为 $O(n)$。
- 空间复杂度：孩子邻接表、深度数组与祖先集合大小均不超过 $n$，总空间复杂度为 $O(n)$。

## 复杂度对比

下表对比两种做法在预处理、单次查询与多组询问扩展下的时间与空间开销：

| 维度 | 解法一（倍增 LCA） | 解法二（BFS + 祖先集合） |
| --- | --- | --- |
| 预处理复杂度 | $O(n \log n)$ | $O(n)$ |
| 单次距离查询 | $O(\log n)$ | $O(n)$ |
| 若扩展为 $q$ 次询问 | $O((n + q) \log n)$ | $O(qn)$ |
| 额外空间 | $O(n \log n)$ | $O(n)$ |

两种写法在本题 $n \leqslant 100$ 时都能毫秒级通过；当题目扩展到 $n, q$ 同达 $10^5$ 级别的多组询问时，解法二会退化为 $O(qn)$，解法一的倍增模板仍能稳定应对。

## 总结

当树上路径的边权取决于移动方向（上行与下行代价不同），或者需要把一条完整路径拆成“点到公共祖先”的两段分别加权时，可以在折返点 $w = \operatorname{lca}(x, y)$ 处把路径断成“$x \to w$ 的上行段”和“$w \to y$ 的下行段”两段独立处理。在只配备了标准无向距离函数 $\operatorname{dist}(u, v) = \text{dep}[u] + \text{dep}[v] - 2 \cdot \text{dep}[\operatorname{lca}(u, v)]$ 的模板里，也不必重写求距逻辑：利用点到自身祖先的距离恰好等于深度差的性质，把整体边数 $\operatorname{dist}(x, y)$ 与上行边数 $\operatorname{dist}(x, w)$ 做线性组合，就能把非对称的上下行代价直接拼出来。这种拆分成立的前提是路径在树上是唯一的，且同一方向上所有边的代价相同；若每条边各自带有不同的上下行边权，就需要改用树上前缀和来分别维护向根与向叶的权值和。
