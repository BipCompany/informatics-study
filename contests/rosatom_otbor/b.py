import sys

input = sys.stdin.readline

n, m = map(int, input().split())

b = list(map(int, input().split()))

s = input().strip()

dp = [(0, 0)]
for i in range(n):
    mn = 200005
    bj = -1
    for j in range(m):
        if b[j] > i + 1:
            continue

        prev = dp[i - b[j] + 1]
        if prev[0] == -1 or prev[0] + 1 >= mn:
            continue

        f = False
        for k in range((b[j] + 1) // 2):
            if (s[i + 1 - b[j] + k] != s[i - k]):
                f = True
                break

        if not f:
            mn = prev[0] + 1
            bj = b[j]

    if mn == 200005:
        mn = -1
    print(mn, bj)
    dp.append((mn, bj))
