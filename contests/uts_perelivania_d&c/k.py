n = int(input())

a = list(map(int, input().split()))
# a = [(i + 1) * 2 for i in range(26)]
h1 = [(0, 0)]
h2 = [(0, 0)]
c1 = 1
c2 = 1
for i in range(n // 2, n):
    for j in range(c1):
        s, p = h1[j]
        h1.append((s + a[i], p + a[i]))
        h1.append((s - a[i], p))
        c1 += 2

for i in range(n // 2):
    for j in range(c2):
        s, p = h2[j]
        h2.append((s + a[i], p + a[i]))
        h2.append((s - a[i], p))
        c2 += 2

h1.sort(key=lambda x: (x[0], -x[1]))
h2.sort(key=lambda x: (x[0], -x[1]))

r = c2 - 1
mx = 0
for l in range(c1):
    while r >= 0 and h1[l][0] + h2[r][0] >= 0:
        if h1[l][0] + h2[r][0] == 0:
            mx = max(mx, h1[l][1] + h2[r][1])
        r -= 1

print(mx)
