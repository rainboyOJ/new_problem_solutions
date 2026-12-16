#!/usr/bin/env python3
import sys
from collections import deque
from cyaron import Graph, IO, randint


def main() -> None:
    kind = randint(1, 10)
    if kind == 1:
        n = 1
    elif kind <= 3:
        n = randint(2, 100)
        tree = Graph.chain(n)
    elif kind <= 6:
        n = randint(2, 100)
        tree = Graph.binary_tree(n)
    else:
        n = randint(2, 100)
        # 构造一般随机二叉树：每个已有节点最多挂两个儿子
        edges = []
        deg = [0] * (n + 1)
        order = list(range(2, n + 1))
        # 打乱非根编号
        for i in range(len(order) - 1, 0, -1):
            j = randint(0, i)
            order[i], order[j] = order[j], order[i]
        candidates = [1]
        for v in order:
            while True:
                p = candidates[randint(0, len(candidates) - 1)]
                if deg[p] < 2:
                    deg[p] += 1
                    edges.append((p, v))
                    candidates.append(v)
                    break
        x = randint(1, n)
        y = randint(1, n)
        io = IO(input_file=sys.stdout, disable_output=True)
        io.input_writeln(n)
        for u, v in edges:
            io.input_writeln(u, v)
        io.input_writeln(x, y)
        return

    io = IO(input_file=sys.stdout, disable_output=True)
    io.input_writeln(n)
    if n > 1:
        adj: list[list[int]] = [[] for _ in range(n + 1)]
        for e in tree.iterate_edges():
            adj[e.start].append(e.end)
            adj[e.end].append(e.start)
        vis = [False] * (n + 1)
        vis[1] = True
        que = deque([1])
        while que:
            u = que.popleft()
            for v in adj[u]:
                if not vis[v]:
                    vis[v] = True
                    io.input_writeln(u, v)
                    que.append(v)

    x = randint(1, n)
    y = randint(1, n)
    io.input_writeln(x, y)


if __name__ == "__main__":
    main()
