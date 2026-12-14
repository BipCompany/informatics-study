n, k = map(int, input().split())

dp = [False] * (1 << k)
for i in map(int, input().split()):
    dp[i] = True


for mask in range(1 << k):
    if dp[mask]:
        continue
