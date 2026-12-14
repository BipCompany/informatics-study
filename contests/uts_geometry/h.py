n = int(input())

a = []
for i in range(n):
    x, y = map(int, input().split())
    a.append((x, y))

a.sort(key=lambda x: (x[1], x[0]))

low = []
high = []
cl = 0
ch = 0
for i in range(n):
    x, y = a[i]
    while ch > 1:
        x1, y1 = high[-2]
        x2, y2 = high[-1]
        if (x2 - x1) * (y - y1) - (x - x1) * (y2 - y1) < 0:
            break
        high.pop()
        ch -= 1

    high.append(a[i])
    ch += 1

    while cl > 1:
        x1, y1 = low[-2]
        x2, y2 = low[-1]
        if (x2 - x1) * (y - y1) - (x - x1) * (y2 - y1) > 0:
            break
        low.pop()
        cl -= 1

    low.append(a[i])
    cl += 1

print(cl + ch - 2)
for i in range(cl):
    print(*low[i])
for i in range(ch - 2, 0, -1):
    print(*high[i])
