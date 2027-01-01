#!/usr/bin/env python3
"""Deterministic independent oracles and maximum-size fixtures for ABC491 practice."""
from collections import deque
from math import gcd
from pathlib import Path
import random
import subprocess
import sys

BIN = Path(sys.argv[1])
rng = random.Random(491)
cases = runs = 0


def check(problem, inp, expected):
    global cases, runs
    expected = list(map(str, expected if isinstance(expected, list) else [expected]))
    for binary in sorted(BIN.glob(problem + "_*")):
        result = subprocess.run([str(binary)], input=inp, text=True,
                                capture_output=True, timeout=10, check=True)
        assert result.stdout.split() == expected and not result.stderr, (
            problem, binary, inp[:500], expected[:30], result.stdout[:300], result.stderr)
        runs += 1
    cases += 1


def line(seq):
    return " ".join(map(str, seq)) + "\n"


def waiting(a):
    ans = 0
    for l in range(len(a)):
        for r in range(l, len(a)):
            pending = {}
            for i in range(l, r + 1):
                if a[i] in pending:
                    ans += i - pending.pop(a[i])
                else:
                    pending[a[i]] = i
    return ans


def lights(n, k, t, c):
    target = sum((ch == "1") << i for i, ch in enumerate(t))
    op = [sum(1 << ((i + j) % n) for j in range(k)) for i in range(n)]
    best = None
    for mask in range(1 << n):
        a = cost = 0
        for i in range(n):
            if mask >> i & 1:
                a ^= op[i]
                cost += c[i]
        if a == target and (best is None or cost < best):
            best = cost
    return -1 if best is None else best


def gcd_records(m, b, c):
    dp = [0] * m
    for x, y in zip(b, c):
        dp = [min(dp[u - 1] + (0 if gcd(u, v) == x else y)
                  for u in range(1, m + 1)) for v in range(1, m + 1)]
    return min(dp)


def coast(points):
    w = max(x for x, y in points)
    h = max(y for x, y in points)
    ans = 0
    for i, s in enumerate(points):
        dist = {s: 0}
        queue = deque([s])
        while queue:
            x, y = queue.popleft()
            edges = [((x + 1, y), 1), ((x - 1, y), 1),
                     ((x, y + 1), 1), ((x, y - 1), 1)]
            if y == 0:
                edges += [((u, 0), 0) for u in range(w + 1)]
            for (u, v), cost in edges:
                if not (0 <= u <= w and 0 <= v <= h):
                    continue
                t = dist[x, y] + cost
                if t < dist.get((u, v), 10**18):
                    dist[u, v] = t
                    (queue.append if cost else queue.appendleft)((u, v))
        ans += sum(dist[t] for t in points[i + 1:])
    return ans


def shortcuts(n, edges, queries):
    ans = []
    for s, u, v in queries:
        g = [[] for _ in range(n)]
        for a, b in edges + [(u, v)]:
            g[a].append(b)
            g[b].append(a)
        dist = [-1] * n
        dist[s] = 0
        queue = deque([s])
        while queue:
            a = queue.popleft()
            for b in g[a]:
                if dist[b] == -1:
                    dist[b] = dist[a] + 1
                    queue.append(b)
        ans.append(sum(dist))
    return ans


def mountain(a, b):
    # マスク・区間を実際に列挙し、変換後の大小を直接比較。
    ans = 0
    for x in range(1 << b):
        t = [v ^ x for v in a]
        for l in range(len(t)):
            for r in range(l + 2, len(t)):
                p = l
                while p < r and t[p] < t[p + 1]:
                    p += 1
                if l < p < r and all(t[k] > t[k + 1] for k in range(p, r)):
                    ans += 1
    return ans


for _ in range(150):
    n = rng.randint(1, 25)
    kinds = rng.randint(1, n)
    a = [rng.randint(1, kinds) for _ in range(n)]
    check("pair_waiting", line([n]) + line(a), waiting(a))

    n, k = rng.randint(1, 10), None
    k = rng.randint(1, n)
    c = [rng.choice([1, rng.randint(1, 50), 10**9]) for _ in range(n)]
    if rng.randrange(2):
        bits = [0] * n
        for i in range(n):
            if rng.randrange(2):
                for j in range(k):
                    bits[(i + j) % n] ^= 1
        t = "".join(map(str, bits))
    else:
        t = "".join(rng.choice("01") for _ in range(n))
    check("circular_lights", line([n, k]) + t + "\n" + line(c), lights(n, k, t, c))

    n, m = rng.randint(1, 10), rng.randint(1, 12)
    b = [rng.randint(1, m) for _ in range(n)]
    c = [rng.randint(1, 10**9) for _ in range(n)]
    check("gcd_records", line([n, m]) + line(b) + line(c), gcd_records(m, b, c))

    n = rng.randint(1, 12)
    points = [(rng.randint(0, 8), rng.randint(0, 8)) for _ in range(n)]
    check("coastal_express", line([n]) + "".join(map(line, points)), coast(points))

    n = rng.randint(2, 30)
    perm = rng.sample(range(n), n)
    edges = [(perm[i], perm[rng.randrange(i)]) for i in range(1, n)]
    queries = [(rng.randrange(n), *rng.sample(range(n), 2)) for _ in range(35)]
    inp = line([n, len(queries)]) + "".join(line(v + 1 for v in t)
                                      for t in edges + queries)
    check("one_day_shortcut", inp, shortcuts(n, edges, queries))

    n, b = rng.randint(1, 15), rng.randint(1, 5)
    a = [rng.randrange(1 << b) for _ in range(n)]
    check("xor_mountain", line([n, b]) + line(a), mountain(a, b))

# 最大入力: 64bit、閉路・境界・再帰のない木処理・状態数と計算量を確認。
n = 100000
m = n // 2
check("pair_waiting", line([n]) + line(list(range(1, m + 1)) * 2),
      m * m * (m + 1) * (m + 2) // 6)
check("pair_waiting", line([n]) + line([1] * n),
      sum((n - length + 1) * (length // 2) for length in range(1, n + 1)))
check("pair_waiting", line([n]) + line(range(1, n + 1)), 0)

n = 200000
c = line([10**9] * n)
for k, target, expected in [(n - 1, "1" * n, n * 10**9), (n, "1" * n, 10**9),
                            (n // 2, "1" * n, 2 * 10**9), (1, "1" * n, n * 10**9),
                            (n, "1" + "0" * (n - 1), -1), (1, "0" * n, 0)]:
    check("circular_lights", line([n, k]) + target + "\n" + c, expected)
check("gcd_records", line([n, 10**9]) + line([10**9] * n) + c, 0)
check("gcd_records", line([n, 10**9]) + line([10**9, 999999937] * (n // 2)) + c,
      (n // 2) * 10**9)
check("gcd_records", line([n, 6]) + line([6, 2] * (n // 2)) +
      line([10**9, 1] * (n // 2)), n // 2 - 1)
check("coastal_express", line([n]) + "0 100000000\n" * (n // 2) +
      "100000000 50000000\n" * (n // 2), (n // 2) ** 2 * 150000000)
check("coastal_express", line([n]) + "".join(line([i, 10**8]) for i in range(n)),
      n * (n * n - 1) // 6)
check("coastal_express", line([n]) + "".join(line([i, 0]) for i in range(n)), 0)
check("one_day_shortcut", line([n, 4]) + "".join(line([i, i + 1]) for i in range(1, n)) +
      line([1, 1, n]) + line([1, 1, 2]) + line([n, 1, n]) + line([n // 2, 1, n]),
      [n * n // 4, n * (n - 1) // 2, n * n // 4, n * n // 4])
# 最大Q。星の葉間に新道があっても、中心からの距離和は変わらない。
check("one_day_shortcut", line([n, n]) + "".join(line([1, i]) for i in range(2, n + 1)) +
      line([1, 2, 3]) * n, [n - 1] * n)
n, b = 100000, 20
check("xor_mountain", line([n, b]) + line(i % 2 for i in range(n)),
      (n - 2) * (1 << (b - 1)))
block = [(1 << i) - 1 for i in range(21)] + [(1 << i) - 1 for i in range(19, -1, -1)]
a = block * 2439 + [0]
assert len(a) == n
check("xor_mountain", line([n, b]) + line(a), 94626651285)
check("xor_mountain", line([n, b]) + line([0] * n), 0)
print(f"independent oracle / boundary: {cases} inputs, {runs} executable checks")
