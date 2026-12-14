n = int(input())
a = []

for i in range(n):
    x, y = map(int, input().split())
    a.append((x, y))

x, y = map(int, input().split())

s = 0
for i in range(n):
    x1, y1 = a[i]
    x2, y2 = a[(i + 1) % n]

    s += x1 * y2 - x2 * y1

f = -1 if s >= 0 else 1
