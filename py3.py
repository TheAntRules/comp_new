# ruff: noqa
from math import floor, ceil, gcd

ii = lambda: int(input())
mi = lambda: map(int, input().split())
lmi, smi = lambda: list(mi()), lambda: set(mi())
llmi = lambda n: [lmi() for _ in range(n)]

yes = lambda: print("YES")
no = lambda: print("NO")
yn = lambda x: print("YES" if x else "NO")

MOD = 10**9 + 7
# ruff: enable
# -----------------------------------------------

for T in range(ii()):
    n, a, b = ii(), lmi(), lmi()
    # if sum(a) > sum(b):
    #     print("no")
    #     continue

    def solve():
        for i in range(n):
            if a[i] > b[i]:
                return False
            if i + 1 < n:
                a[i + 1] -= b[i] - a[i]
        return True

    yn(solve())
