#!/usr/bin/env python3
# Author by Rainboy blog: https://rainboylv.com github: https://github.com/rainboylvx
# rbook: -> https://rbook.roj.ac.cn  https://rbook2.roj.ac.cn
# rainboy的学习导航网站: https://idx.roj.ac.cn
# create_at: 2026-12-01 15:45
# update_at: 2026-12-01 16:02

import sys

sys.setrecursionlimit(10**6)


def solve() -> None:
    s = sys.stdin.readline().strip()

    # 0 号节点为虚拟根节点：is_opt=False 表示本身不触发翻转，children 保存子节点列表
    is_opt: list[bool] = [False]
    ch: list[str] = [""]
    children: list[list[int]] = [[]]
    stk: list[int] = [0]

    # 扫描原串，显式构建表达式树
    for c in s:
        if c == "(":
            u = len(is_opt)
            is_opt.append(True)
            ch.append("")
            children.append([])
            children[stk[-1]].append(u)
            stk.append(u)
        elif c == ")":
            stk.pop()
        else:
            u = len(is_opt)
            is_opt.append(False)
            ch.append(c)
            children.append([])
            children[stk[-1]].append(u)

    out: list[str] = []

    def dfs(u: int, flip: bool) -> None:
        """在表达式树上递归下放翻转奇偶性并收集答案。"""
        if u != 0 and not is_opt[u]:
            out.append(ch[u].swapcase() if flip else ch[u])
            return

        next_flip = flip ^ is_opt[u]  # 经过 opt 节点时取反，相邻两层在此抵消
        order = reversed(children[u]) if next_flip else children[u]
        for v in order:
            dfs(v, next_flip)

    dfs(0, False)
    sys.stdout.write("".join(out) + "\n")


if __name__ == "__main__":
    solve()
