n = int(input())

par = [i for i in range(n)]
rank = [1] * n

def find_par(x):
    if x == par[x]:
        return x

    y = find_par(par[x])
    par[x] = y
    return y

def merge_par(x, y):
    x = find_par(x)
    y = find_par(y)

    if x == y:
        return

    if x < y:
        x, y = y, x
    par[x] = y
    if rank[x] == rank[y]:
        rank[x] += 1

arr = []
dist = []
for i in range(n):
    x, y = map(int, input().split())
    arr.append((x, y))
    for j in range(i):
        x1, y1 = arr[j]
        dist.append((((x1 - x) * (x1 - x) + (y1 - y) * (y1 - y)) ** 0.5, j, i))

m = int(input())
for _ in range(m):
    a, b = map(int, input().split())
    a -= 1
    b -= 1
    merge_par(a, b)

dist.sort()

r = 0
for w, a, b in dist:
    if find_par(a) != find_par(b):
        merge_par(a, b)
        r += w

print(r)
