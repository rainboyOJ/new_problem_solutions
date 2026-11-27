#!/usr/bin/env python3
import sys
import math
from cyaron import IO, randint

def main():
    io = IO(input_file=sys.stdout, disable_output=True)
    a = randint(1, 1 << 20)
    max_b = int(math.log2(a))
    b = randint(0, max_b)
    io.input_writeln(a, b)

if __name__ == "__main__":
    main()
