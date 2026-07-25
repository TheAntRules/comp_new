class SegmentTree:
    """
    Default val:
    sum - 0
    gcd = 0
    max - -float("inf")
    min - float("inf")
    """

    def __init__(self, inp, func=lambda a, b: a + b, default_val=0):
        self.func = func
        self.default_val = default_val
        self.n = len(inp)
        self.st = [0] * (2 * self.n)
        for i in range(self.n):
            self.st[i + self.n] = inp[i]
        for i in range(self.n - 1, 0, -1):
            self.st[i] = self.func(self.st[i * 2], self.st[i * 2 + 1])

    def update(self, index, value):
        pos = index + self.n
        self.st[pos] = value
        pos //= 2
        while pos > 0:
            self.st[pos] = self.func(self.st[pos * 2], self.st[pos * 2 + 1])
            pos //= 2

    def query(self, l, r):
        l += self.n
        r += self.n
        res_l = self.default_val
        res_r = self.default_val
        while l <= r:
            if l % 2:
                res_l = self.func(res_l, self.st[l])
                l += 1
            if not r % 2:
                res_r = self.func(self.st[r], res_r)
                r -= 1
            l //= 2
            r //= 2
        return self.func(res_l, res_r)
