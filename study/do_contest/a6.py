n, q = map(int, input().split())

a = list(map(int, input().split()))

sz = 1
while sz < n:
    sz <<= 1

t = [-1] * (sz * 2)

cols = [0] * q
for i in range(q):
    l, r, c = map(int, input().split())
    cols[i] = c
    l += sz - 1
    r += sz - 1
    while l <= r:
        if l & 1:
            t[l] = i
            l += 1
        if not (r & 1):
            t[r] = i
            r -= 1
        l >>= 1
        r >>= 1

for i in range(1, sz * 2):
    t[i] = max(t[i], t[i // 2])

for i in range(n):
    print(cols[t[sz + i]] if t[sz + i] != -1 else a[i], end=' ')
