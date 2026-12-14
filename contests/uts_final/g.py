import heapq

n = int(input())

a = list(map(int, input().split()))
hp = []
for i in range(n - 1):
    hp.append((-abs(a[i] - a[i + 1]), i, i + 1))

heapq.heapify(hp)

s = 0
vis = [False] * n
while hp:
    score, l, r = heapq.heappop(hp)
    if vis[l] or vis[r]:
        continue

    s -= score
    vis[l] = True
    vis[r] = True
    if l == 0 or r == n - 1:
        continue

    heapq.heappush(hp, (-abs(a[l - 1] - a[r + 1]), l - 1, r + 1))

print(s)
