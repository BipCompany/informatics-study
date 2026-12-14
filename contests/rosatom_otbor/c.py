n = int(input())

a = list(map(int, input().split()))
s = set(a)

len_s = len(s)
occured = [0] * len_s
ord = {}
for i, j in enumerate(sorted(s, reverse=True)):
    ord[j] = i

dp = [0] * 31

ans = []

f = False
for i in a:
    if f:
        ans.append(-1)
        continue
    for j in range(31):
        if i & (1 << j) and dp[j] > i:
            f = True
            break
    if f:
        ans.append(-1)
        continue
    for j in range(31):
        if i & (1 << j) and i > dp[j]:
            dp[j] = i

    idx = ord[i] + 1
    while idx <= len_s:
        occured[idx - 1] += 1
        idx += (idx & -idx)

    inverse = 0
    idx = ord[i]
    while idx:
        inverse += occured[idx - 1]
        idx -= idx & -idx

    ans.append(ans[-1] + inverse if ans else inverse)

print(*ans)
