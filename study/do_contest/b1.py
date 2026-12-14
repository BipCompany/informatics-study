from bisect import bisect_right


n, q = map(int, input().split())

a = list(map(int, input().split()))

sz = 1
while sz < n:
    sz <<= 1
t = [[] for _ in range(sz * 2)]

for i in range(n):
    t[sz + i].append(a[i])

for i in range(sz - 1, 0, -1):
    a1 = t[i * 2]
    a2 = t[i * 2 + 1]
    ln1 = len(a1)
    ln2 = len(a2)
    l = 0
    r = 0

    while l < ln1 and r < ln2:
        if a1[l] <= a2[r]:
            t[i].append(a1[l])
            l += 1
        else:
            t[i].append(a2[r])
            r += 1

    while l < ln1:
        t[i].append(a1[l])
        l += 1

    while r < ln2:
        t[i].append(a2[r])
        r += 1

for _ in range(q):
    l, r, x = map(int, input().split())

    l = l + sz - 1
    r = r + sz - 1

    s = 0
    while l <= r:
        if l & 1:
            s += bisect_right(t[l], x)
            l += 1
        if not (r & 1):
            s += bisect_right(t[r], x)
            r -= 1
        l >>= 1
        r >>= 1
    print(s)
