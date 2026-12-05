#!/usr/bin/env python3
import sys
from cyaron import IO, randint


def main():
    io = IO(input_file=sys.stdout, disable_output=True)
    mode = randint(1, 6)

    if mode == 1:
        # 最小与极小边界：n = 1 或极小规模
        n = randint(1, 5)
        io.input_writeln(n)
        io.input_writeln([randint(1, 200000) for _ in range(n)])
    elif mode == 2:
        # 全 1 退化数据：检验小步长极限分支
        n = randint(20, 400)
        io.input_writeln(n)
        io.input_writeln([1] * n)
    elif mode == 3:
        # 全部无法跳跃的大步长数据：step[i] > n
        n = randint(10, 400)
        io.input_writeln(n)
        io.input_writeln([randint(n, 200000) for _ in range(n)])
    elif mode == 4:
        # 阈值附近混合数据：step[i] 集中在 sqrt(n) 两侧
        n = randint(50, 1500)
        b = max(1, int(n ** 0.5))
        io.input_writeln(n)
        io.input_writeln([randint(max(1, b - 3), b + 3) for _ in range(n)])
    elif mode == 5:
        # 偏小步长随机数据
        n = randint(50, 1500)
        b = max(2, int(n ** 0.5) + 5)
        io.input_writeln(n)
        io.input_writeln([randint(1, b) for _ in range(n)])
    else:
        # 一般中等规模随机数据
        n = randint(2, 1500)
        io.input_writeln(n)
        io.input_writeln([randint(1, min(n * 2, 200000)) for _ in range(n)])


if __name__ == "__main__":
    main()
