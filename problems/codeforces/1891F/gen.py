#!/usr/bin/env python3
import sys
import random

def main():
    io_out = sys.stdout
    t = random.randint(1, 3)
    io_out.write(f"{t}\n")
    for _ in range(t):
        q = random.randint(1, 1000)
        io_out.write(f"{q}\n")
        sz = 1
        for _ in range(q):
            # 随机选择操作 1 还是操作 2
            op = random.randint(1, 2)
            if op == 1:
                v = random.randint(1, sz)
                io_out.write(f"1 {v}\n")
                sz += 1
            else:
                v = random.randint(1, sz)
                x = random.randint(-10**6, 10**6)
                io_out.write(f"2 {v} {x}\n")

if __name__ == "__main__":
    main()
