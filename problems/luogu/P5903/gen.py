#!/usr/bin/env python3
import sys
from collections import deque
from cyaron import Graph, IO, randint


def tree_to_parents(n: int, mode: str) -> list[int]:
    if mode == "chain":
        tree = Graph.chain(n)
    elif mode == "flower":
        tree = Graph.flower(n)
    elif mode == "binary":
        tree = Graph.binary_tree(n)
    else:
        chain_ratio = randint(0, 4) / 10.0
        flower_ratio = randint(0, 4) / 10.0
        tree = Graph.tree(n, chain=chain_ratio, flower=flower_ratio)

    adj: list[list[int]] = [[] for _ in range(n + 1)]
    for e in tree.iterate_edges():
        adj[e.start].append(e.end)
        adj[e.end].append(e.start)

    root = 1 if mode == "chain" else randint(1, n)
    parent = [0] * (n + 1)
    vis = [False] * (n + 1)
    vis[root] = True
    que = deque([root])
    while que:
        u = que.popleft()
        for v in adj[u]:
            if not vis[v]:
                vis[v] = True
                parent[v] = u
                que.append(v)
    return parent


def main() -> None:
    if len(sys.argv) >= 4:
        n = int(sys.argv[1])
        q = int(sys.argv[2])
        mode = sys.argv[3]
    else:
        kind = randint(1, 10)
        if kind == 1:
            n = 2
            q = randint(1, 20)
            mode = "chain"
        elif kind <= 3:
            n = randint(2, 300)
            q = randint(1, 800)
            mode = "chain"
        elif kind <= 5:
            n = randint(2, 300)
            q = randint(1, 800)
            mode = "flower"
        elif kind == 6:
            n = randint(2, 300)
            q = randint(1, 800)
            mode = "binary"
        else:
            n = randint(2, 300)
            q = randint(1, 800)
            mode = "random"

    seed = randint(1, (1 << 32) - 1)
    parent = tree_to_parents(n, mode)

    io = IO(input_file=sys.stdout, disable_output=True)
    io.input_writeln(n, q, seed)
    io.input_writeln(parent[1:])


if __name__ == "__main__":
    main()
