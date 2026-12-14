import sys

input = sys.stdin.readline

n, k, hhmm = input().split()
n = int(n)
k = int(k)
hh, mm = map(int, hhmm.split(':'))

topen = hh * 60 + mm

scanline = []

for i in range(n):
    hhmm, d = input().split()
    d = int(d)
    hh, mm = map(int, hhmm.split(':'))
    t = hh * 60 + mm
    if t < topen:
        t += 1440
    scanline.append((t, 1, i))
    scanline.append((t + d + k, 0, i))

scanline.sort()

sz = 1
while sz < n + 5:
    sz <<= 1

tr = [100005] * (sz * 2)

for i in range(n + 5):
    tr[sz + i] = i + 1
for i in range(sz - 1, 0, -1):
    tr[i] = min(tr[i * 2], tr[i * 2 + 1])

ret = [0] * n

for t, op, idx in scanline:
    if op == 0:
        v = ret[idx] + sz - 1
        tr[v] = v - sz + 1
        v >>= 1
        while v > 0:
            tr[v] = min(tr[v * 2], tr[v * 2 + 1])
            v >>= 1

    else:
        ret[idx] = tr[1]
        v = tr[1] - 1 + sz
        tr[v] = 100005
        v >>= 1
        while v > 0:
            tr[v] = min(tr[v * 2], tr[v * 2 + 1])
            v >>= 1

print(max(ret))
print(*ret)
