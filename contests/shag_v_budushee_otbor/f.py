import sys, heapq

input = sys.stdin.readline

n, m = map(int, input().split())

k = list(map(int, input().split()))

g = [[] for _ in range(n)]
for _ in range(m):
    a, b, t = map(int, input().split())
    a -= 1
    b -= 1
    g[a].append((b, t))

hp = []

res = [-1] * n

for i in range(n):
    if k[i] == 0:
        heapq.heappush(hp, (0, i))
        k[i] = 1

while hp:
    t, v = heapq.heappop(hp)
    k[v] -= 1
    if k[v] != 0:
        continue

    res[v] = t

    for u, tadd in g[v]:
        heapq.heappush(hp, (t + tadd, u))

print(*res)
