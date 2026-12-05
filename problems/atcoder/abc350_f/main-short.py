#!/usr/bin/env python3
# Author by Rainboy blog: https://rainboylv.com github: https://github.com/rainboylvx
# rbook: -> https://rbook.roj.ac.cn  https://rbook2.roj.ac.cn
# rainboy的学习导航网站: https://idx.roj.ac.cn
# create_at: 2026-12-01 16:06
# update_at: 2026-12-01 16:06

import sys

sys.setrecursionlimit(10**6)

type ExprNode = list["ExprNode"] | str  # 表达式树节点：list 表示括号 opt 节点，str 表示字母叶子


def solve() -> None:
    s = sys.stdin.readline().strip()

    # 用嵌套列表直接表示表达式树：括号对应子列表，字母直接追加为字符串叶子
    root: list[ExprNode] = []
    stk: list[list[ExprNode]] = [root]
    for c in s:
        if c == "(":
            node: list[ExprNode] = []
            stk[-1].append(node)
            stk.append(node)
        elif c == ")":
            stk.pop()
        else:
            stk[-1].append(c)

    out: list[str] = []

    def dfs(node: ExprNode, flip: bool) -> None:
        """在嵌套列表上递归下放翻转状态并收集答案。"""
        if isinstance(node, str):
            out.append(node.swapcase() if flip else node)
            return
        next_flip = not flip  # 进入一层括号，翻转状态取反（两次抵消）
        for child in (reversed(node) if next_flip else node):
            dfs(child, next_flip)

    for child in root:
        dfs(child, False)

    sys.stdout.write("".join(out) + "\n")


if __name__ == "__main__":
    solve()
