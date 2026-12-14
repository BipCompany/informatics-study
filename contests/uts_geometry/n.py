from math import acos


n = int(input())

a = []
for i in range(n):
    x, y = map(int, input().split())
    a.append((x, y))

fx = 0
fy = 0
sx = 0
sy = 0
tx = 0
ty = 0

for c, i in enumerate(range(n + 1)):
    tx, ty = a[i % n]
    if c > 1 and (tx - fx) * (sy - fy) - (sx - fx) * (ty - fy) <= 0:
        print("NO")
        break
    fx, sx = sx, tx
    fy, sy = sy, ty
else:
    print("YES")
