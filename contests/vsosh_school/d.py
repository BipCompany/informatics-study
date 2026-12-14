n = int(input())
m = int(input())
q = int(input())

a = []
for i in range(q):
    x = int(input())
    y = int(input())
    a.append((n - x + 1, m - y + 1))

a.sort(reverse=True)

ym = 0
s = 0
for x, y in a:
    if y > ym:
        s += (y - ym) * x
        ym = y

print(n * m - s)
