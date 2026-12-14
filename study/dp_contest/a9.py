from pprint import pp


n = int(input())
a = list(map(int, input().split()))

dp = [[0] * n for _ in range(n)]
pref = [0]
for i in range(n):
    pref.append(pref[-1] + a[i])

for i in range(n):
    dp[i][i] = pref[i + 1] - pref[i]

for i in range(1, n):
    for j in range(i - 1, -1, -1):
        s = pref[i + 1] - pref[j]
        dp[i][j] = max(s - dp[i - 1][j], s - dp[i][j + 1])

print(dp[-1][0])
