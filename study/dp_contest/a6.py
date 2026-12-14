n = int(input())
a = sorted(map(int, input().split()))

dp = [0] * (n)
dp[1] = a[1] - a[0]
dp[0] = 10000000000000

for i in range(2, n):
    dp[i] = min(dp[i - 1], dp[i - 2]) + a[i] - a[i - 1]

print(dp[-1])
