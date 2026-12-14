r, c = map(int, input().split())

a = [[] for _ in range(r)]
for i in range(r):
    s = input()
    for j in s:
        a[i].append(j)
q = int(input())
b = {}
mx = 0
for i in range(q):
    s = input()
    b[s] = False
    mx = max(mx, len(s))

vis = []
def dfs(x, y, s, n):
    if n == mx:
        for i in b:
            if i in s:
                b[i] = True
        return
    xx = [1, -1, 0, 0]
    yy = [0, 0, 1, -1]
    f = True
    for i in range(4):
        if x + xx[i] >= 0 and x + xx[i] < r and y + yy[i] >= 0 and y + yy[i] < c and (x + xx[i], y + yy[i]) not in vis:
            vis.append((x + xx[i], y + yy[i]))
            dfs(x + xx[i], y + yy[i], s + a[x + xx[i]][y + yy[i]], n + 1)
            _ = vis.pop()
            f = False
    if f:
        for i in b:
            if i in s:
                b[i] = True

for i in range(r):
    for j in range(c):
        vis = [(i, j)]
        dfs(i, j, a[i][j], 1)

for i, j in b.items():
    if j:
        print("YES")
    else:
        print("NO")
