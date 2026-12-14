n, a = map(int ,input().split())
dp = [0] * n
# dp[0] = 1

for i in range(0, min(n, a)):
    dp[i] = 2 ** i
for i in range(min(a, n), n):
    for j in range(1, min(i, a) + 1):
        dp[i] += dp[i - j]

# print(dp)
print(dp[-1])
