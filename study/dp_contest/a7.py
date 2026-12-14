n, s = map(int, input().split())

w = []
c = []
for i in range(n):
    ww, cc = map(int, input().split())
    w.append(ww)
    c.append(cc)

dp = [[0] * (s + 1) for i in range(n + 1)]

for ww in range(1, s + 1):
    for i in range(1, n + 1):
        if w[i - 1] <= ww:
            dp[i][ww] = max(dp[i - 1][ww - w[i - 1]] + c[i - 1], dp[i - 1][ww])
        else:
            dp[i][ww] = dp[i - 1][ww]

# for i in range(n + 1):
#     print(dp[i])
print(dp[-1][-1])
