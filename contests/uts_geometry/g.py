n = int(input())

a = []
for i in range(n):
    cx, cy = map(int, input().split())
    a.append((cx, cy))

s = 0
for i in range(n):
    x1, y1 = a[i]
    x2, y2 = a[(i + 1) % n]
    s += x2 * y1 - x1 * y2

print(s / 2)
