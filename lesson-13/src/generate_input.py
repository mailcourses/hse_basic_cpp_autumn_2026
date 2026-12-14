#! /usr/bin/env python3

import random
import string

def generate_num():
    return random.randint(0, 2 ** 8 - 1)

def main():
    res = 0
    for _ in range(1000):
        num = generate_num()
        print(num)
        res += num
    with open('task1.a', 'w') as ifd:
        ifd.write(f"{str(res)}\n")

if __name__ == "__main__":
    main()
