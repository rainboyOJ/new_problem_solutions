#!/usr/bin/env python3
import sys
from cyaron import IO, randint

LETTERS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ"


def rand_letter() -> str:
    return LETTERS[randint(0, len(LETTERS) - 1)]


def main() -> None:
    io = IO(input_file=sys.stdout, disable_output=True)
    mode = randint(1, 5)

    if mode == 1:
        # 极小规模或纯空括号序列
        pairs = randint(1, 10)
        res: list[str] = []
        bal = 0
        for _ in range(2 * pairs):
            if bal == 0:
                res.append("(")
                bal += 1
            elif len(res) + bal >= 2 * pairs:
                res.append(")")
                bal -= 1
            else:
                if randint(0, 1) == 0:
                    res.append("(")
                    bal += 1
                else:
                    res.append(")")
                    bal -= 1
        io.input_writeln("".join(res))
        return

    if mode == 2:
        # 深度嵌套退化链：((((...letters...))))
        depth = randint(1, 200)
        mid = "".join(rand_letter() for _ in range(randint(0, 20)))
        io.input_writeln("(" * depth + mid + ")" * depth)
        return

    # 随机合法括号与字母混合序列
    n_pairs = randint(1, 300)
    res = []
    bal = 0
    rem_open = n_pairs
    while rem_open > 0 or bal > 0:
        # 随机插入若干字母
        for _ in range(randint(0, 3)):
            res.append(rand_letter())
        if rem_open > 0 and (bal == 0 or randint(0, 1) == 0):
            res.append("(")
            bal += 1
            rem_open -= 1
        else:
            res.append(")")
            bal -= 1
    for _ in range(randint(0, 3)):
        res.append(rand_letter())
    if not res:
        res.append(rand_letter())
    io.input_writeln("".join(res))


if __name__ == "__main__":
    main()
