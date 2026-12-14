n, x = map(int, input().split())

a = [0] + sorted(map(int, input().split())) + [x]
dp = [[float("inf")] * (n + 2) for _ in range(n + 2)]
for i in range(n + 1):
    dp[i][i + 1] = 0

for i in range(2, n + 2):
    for j in range(n + 2 - i):
        for k in range(j + 1, j + i):
            dp[j][j + i] = min(dp[j][j + i], dp[j][k] + dp[k][j + i] + a[j + i] - a[j])

# for i in dp:
#     print(i)

print(dp[0][n + 1])
