n = int(input())
a = list(map(int, input().split()))

vals = sorted(a)
ord = {}
for i in range(n):
    ord[vals[i]] = i

vis = [0] * n

for i in a:
    idx = ord[i]
    vis[idx] = 1
    if idx != 0 and vals[idx - 1] == i - 1:
        vis[idx] += vis[idx - 1]

mx = max(vis)

for i in range(n):
    if vis[i] == mx:
        print(mx)
        for j in vals[i - mx + 1:i + 1]:
            print(ord[j] + 1, end=' ')
        break
