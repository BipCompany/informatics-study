n, m, k = map(int, input().split())

bad = [[0] * m for _ in range(n)]
for i in range(k):
    x, y = map(int, input().split())
    bad[x - 1][y - 1] = 1

MOD = 1000000007
dp = [[0] * m for _ in range(n)]
dp[0][0] = 1 if not bad[0][0] else 0
for i in range(1, n):
    dp[i][0] = dp[i - 1][0] % MOD
    if bad[i][0]:
        dp[i][0] = 0
for i in range(1, m):
    dp[0][i] = dp[0][i - 1] % MOD
    if bad[0][i]:
        dp[0][i] = 0

for i in range(1, n):
    for j in range(1, m):
        dp[i][j] = (dp[i - 1][j] + dp[i][j - 1]) % MOD
        if bad[i][j]:
            dp[i][j] = 0
print(dp[-1][-1])
