# 510C Fox And Names

## 题目描述

Fox Ciel 准备在 FOCS（Foxes Operated Computer Systems，简称“Fox”）上发表论文。她听说一个传闻：论文上的作者名单总是按字典序排列的。

但她查了几个例子后发现，有时候并非如此。有些论文的作者名字并没有按通常意义上的字典序排列。不过，她发现只要稍微调整字母表中字母的顺序，作者名单就能变成字典序排列！

她想知道，是否存在一种拉丁字母的顺序，使得她提交的论文上的名字是按字典序排列的。如果有，你需要找出任意一种这样的字母顺序。

字典序的定义如下：比较 *s* 和 *t* 时，先找到最左边第一个不同的字符位置：*s*<sub>*i*</sub> ≠ *t*<sub>*i*</sub>。如果没有（也就是说 *s* 是 *t* 的前缀，或者反过来），那么较短的字符串更小。否则，比较字符 *s*<sub>*i*</sub> 和 *t*<sub>*i*</sub> 在字母表中的顺序。

## 输入格式

第一行一个整数 *n*（1 ≤ *n* ≤ 100），表示名字的数量。

接下来 *n* 行，每行一个字符串 *name*<sub>*i*</sub>（1 ≤ |*name*<sub>*i*</sub>| ≤ 100），表示第 *i* 个名字。所有名字只包含小写拉丁字母，且互不相同。

## 输出格式

如果存在一种字母顺序，使得给定的名字按该顺序的字典序排列，输出这种字母顺序的任意一种排列（即先输出修改后字母表的第一个字母，再输出第二个，依此类推）。

如果不存在，输出单词 "Impossible"（不带引号）。

## 输入输出样例 #1

### 输入 #1

```
3
rivest
shamir
adleman
```

### 输出 #1

```
bcdefghijklmnopqrsatuvwxyz
```

## 输入输出样例 #2

### 输入 #2

```
10
tourist
petr
wjmzbmr
yeputons
vepifanov
scottwu
oooooooooooooooo
subscriber
rowdark
tankengineer
```

### 输出 #2

```
Impossible
```

## 输入输出样例 #3

### 输入 #3

```
10
petr
egor
endagorion
feferivan
ilovetanyaromanova
kostka
dmitriyh
maratsnowbear
bredorjaguarturnik
cgyforever
```

### 输出 #3

```
aghjlnopefikdmbcqrstuvwxyz
```

## 输入输出样例 #4

### 输入 #4

```
7
car
care
careful
carefully
becarefuldontforgetsomething
otherwiseyouwillbehacked
goodluck
```

### 输出 #4

```
acbdefhijklmnogpqrstuvwxyz
```
