from collections import deque
import sys

input = sys.stdin.readline

n, m = map(int, input().split())

w = m + 2
bord = '#' * w
rows = [bord]
for i in range(n):
    rows.append('#' + input().strip() + '#')
rows.append(bord)

a = ''.join(rows)
sz = len(a)
s = a.index('S')
f = a.index('F')

go = []
for step in (1, -1, w, -w):
    nxt = [0] * sz

    if step > 0:
        ord = range(sz - 1, -1, -1)
    else:
        ord = range(sz)

    for v in ord:
        if a[v] == '#':
            continue

        u = v + step
        if a[u] == '#':
            nxt[v] = v
        elif a[u] == 'B':
            nxt[v] = u
        else:
            nxt[v] = nxt[u]

    go.append(nxt)

d = [-1] * sz
d[s] = 0
q = deque([s])

while q:
    v = q.popleft()
    if v == f:
        break

    for nxt in go:
        u = nxt[v]
        if d[u] == -1:
            d[u] = d[v] + 1
            q.append(u)

print(d[f])
