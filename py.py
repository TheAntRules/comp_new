# ruff: noqa
import sys, time, random, math
from math import floor, ceil, gcd
from collections import deque, Counter
from bisect import bisect, bisect_left, bisect_right
from types import GeneratorType


# Use as:
# @recursion
# def dfs(...):
#     x = yield dfs(...)
#     yield answer
def recursion(f, stack=[]):
    def wrappedfunc(*args, **kwargs):
        if stack:
            return f(*args, **kwargs)
        to = f(*args, **kwargs)
        while True:
            if type(to) is GeneratorType:
                stack.append(to)
                to = next(to)
            else:
                stack.pop()
                if not stack:
                    return to
                to = stack[-1].send(to)

    return wrappedfunc


input = sys.stdin.readline
binary = lambda n: bin(n)[2:]
bintoint = lambda s: int(s, 2)
xor = lambda a, b: a ^ b
ceildiv = lambda a, b: (a + b - 1) // b
si = lambda: input().strip()
ii = lambda: int(input())
mi = lambda: map(int, input().split())
lmi, smi = lambda: list(mi()), lambda: set(mi())
llmi = lambda n: [lmi() for _ in range(n)]
yes = lambda: print("YES")
no = lambda: print("NO")
yn = lambda x: print("YES" if x else "NO")
out = lambda x: sys.stdout.write(str(x) + "\n")
out_list = lambda a: sys.stdout.write(" ".join(map(str, a)) + "\n")
DIR4 = [(x, y) for x in range(-1, 2) for y in range(-1, 2) if abs(x) + abs(y) == 1]
DIR8 = [(x, y) for x in range(-1, 2) for y in range(-1, 2) if abs(x) + abs(y) >= 1]
MOD = 10**9 + 7
MOD998 = 998_244_353
INF = float("inf")
# ruff: enable
# -----------------------------------------------


def solve():
    n, k = mi()
    a = lmi()


if __name__ == "__main__":
    tc = True
    for _ in range(ii() if tc else 1):
        solve()
