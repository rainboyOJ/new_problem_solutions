#!/usr/bin/env python3
import sys
from cyaron import IO, randint

def main():
    io = IO(input_file=sys.stdout, disable_output=True)
    n = randint(2, 15)
    # 随机生成一些有向有权边
    edges = set()
    for u in range(1, n + 1):
        for v in range(1, n + 1):
            if u != v and randint(1, 100) <= 30:
                w = randint(1, 100)
                edges.add((u, v, w))
                
    m = len(edges)
    io.input_writeln(n, m)
    for u, v, w in edges:
        io.input_writeln(u, v, w)

if __name__ == "__main__":
    main()
