n = int(input())
a = list(map(int, input().split()))

sz = 1
while sz < n + 1:
    sz <<= 1

t = [1000000000] * (sz * 2)
idx = sz
while idx:
    t[idx] = 0
    idx >>= 1

delete = [[] for _ in range(n + 1)]
for i in range(n):
    exp = i + a[i] + 1
    if (exp <= n):
        delete[exp].append(i)

for i in range(1, n + 1):
    for j in delete[i]:
        idx = sz + j
        t[idx] = 1000000000
        idx >>= 1
        while idx:
            t[idx] = min(t[idx * 2], t[idx * 2 + 1])
            idx >>= 1

    r = i + sz
    l = max(0, i - a[i - 1]) + sz
    best = 1000000000
    while l <= r:
        if l & 1:
            best = min(best, t[l])
            l += 1
        if not (r & 1):
            best = min(best, t[r])
            r -= 1
        l >>= 1
        r >>= 1

    t[sz + i] = best + 1
    idx = sz + i
    idx >>= 1
    while idx:
        t[idx] = min(t[idx * 2], t[idx * 2 + 1])
        idx >>= 1

    # print(*t[sz:sz + n + 1])

print(t[sz + n])
