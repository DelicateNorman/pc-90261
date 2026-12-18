"""Optional diagnostic: unrestricted propagation by first successful block."""

import sys
from math import comb
import numpy as np

B = 14
M = 2663
W = B + 1


def read(path):
    raw = np.loadtxt(path, dtype=np.int64)
    h = {}
    pos = 0
    for b in [1, 3, 5, 7, 9, 11, 13, 14]:
        r = (b + 1) ** 2
        h[b] = raw[pos : pos + r * r].T.reshape(3, r, r) / 4**b
        pos += r * r
    assert raw.shape == (pos, 3)
    return h


def free():
    # Method of images in the wall at -1/2
    a = np.zeros((M + 1, 2 * W))
    for j in range(M + 1):
        v = comb(j, j // 2)
        for k in range(j % 2, min(j + 1, 2 * W), 2):
            a[j, k] = v / 2**j
            v = v * (j - k) // (j + k + 2)
    i = np.arange(W)
    return a[:, abs(i[:, None] - i)] + a[:, i[:, None] + i + 1]


def test(h):
    w = free()
    score = np.zeros(M + 1)
    for c, sign in enumerate((1, 1, -1)):
        # prefix avoiding a hit on the preceding full blocks, at small states
        f = np.broadcast_to(w[::B, 0, :, None], (len(w[::B]), W, W)).copy()
        for i in range(len(f)):
            t = i * B
            if t + B <= M:
                v = (f[i].ravel() @ h[B][c]).reshape(W, W)
                g = w[: M - t - B + 1 : B]
                f[i + 1 :] -= g @ v @ g
                score[t + B :] += sign * w[: M - t - B + 1, 0, :] @ v.sum(axis=0)
            for r in range(1, min(B, M - t + 1), 2):
                z = f[i, : r + 1, : r + 1].ravel()
                score[t + r] += sign * z @ h[r][c, :, :: r + 1].sum(axis=1)
    return score[1::2]


def check(z):
    exact = [1, 14, 208, 3158, 48520, 751112, 11688448]
    assert all(
        abs(z[i] - (0.5 - k / 4 ** (2 * i + 1))) < 1e-14 for i, k in enumerate(exact)
    )
    assert z[1:-1].min() > 0.250037 and z[-1] < 0.25
    assert 2 + np.argmin(z[1:-1]) == 1326
    assert abs(z[7] - 0.3250922281295061) < 1e-13
    assert abs(z[1325] - 0.2500374441584363) < 1e-10
    assert abs(z[-1] - 0.24999915215307122) < 1e-10


if __name__ == "__main__":
    tables = read(sys.argv[1])
    z = test(tables)
    check(z)
    print("Renewal minimum (excluding endpoints) and last value:", z[1:-1].min(), z[-1])
    for r, c in ((3, 2), (14, 1), (14, 0)):
        h = {key: a.copy() for key, a in tables.items()}
        h[r][c, 0, 0 if r < B else r + 2] += 1 / 4**r
        try:
            check(test(h))
        except AssertionError:
            print("Rejected altered unit at", r, c)
            continue
        raise AssertionError("mutation not detected")
