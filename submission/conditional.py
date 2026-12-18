# Direct height tests only (no pairing information for crossings)
from itertools import accumulate, product
from collections import Counter
from fractions import Fraction


def label(s):
    h = [0, *accumulate(s)]
    p = []
    for i in range(len(s)):
        if s[i] == 1:
            for j in range(i + 1, len(s)):
                if h[j + 1] == h[i]:
                    p.append((i + 1, j + 1))
                    break
    return tuple(p)


def raw(s):
    h = [0, *accumulate(s)]
    left = {i for i in range(0, len(h), 2) if all(v > h[i] for v in h[:i])}
    right = {i for i in range(0, len(h), 2) if all(v > h[i] for v in h[i + 1 :])}
    e = {
        (i, j)
        for i in range(0, len(h), 2)
        for j in range(i + 2, len(h), 2)
        if h[i] == h[j] < min(h[i + 1 : j])
    }
    return left, right, e


def diag(x, y):
    a, b, f = x
    c, d, g = y

    def connects(s, t):
        r = set(s)
        while True:
            old = len(r)
            for i, j in f | g:
                if i in r or j in r:
                    r.update((i, j))
            if len(r) == old:
                return bool(r & t)

    return connects(a, d), connects(c, b)


x = ((1, 2), (3, 4), (5, 6), (9, 10), (11, 12))
z = tuple(sorted((14 - j, 14 - i) for i, j in x))
words = [(label(s), raw(s)) for s in product((-1, 1), repeat=13)]
for q in (3, None):
    c = Counter(
        diag(a, b)
        for p, a in words
        if p in (x, z)
        for r, b in words
        if q is None or 13 - 2 * len(r) == q
    )
    if q == 3:
        assert (c[1, 1], c[0, 1], c[1, 0], c[0, 0]) == (4684, 4468, 4468, 4684)
    else:
        assert Fraction(c[1, 1], c.total()) == Fraction(7347, 32768)
    print(q, c, Fraction(c[1, 1], c.total()))
