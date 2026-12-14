n = int(input())
a = map(int, input().split())

dp = [i for i in a]
for i in range(1, n + 1):
    dp[i] += max(dp[max(0, i - 3):i])

print(dp[-1])
