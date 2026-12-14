n, q = map(int, input().split())

a = list(map(int, input().split()))

sz = 1
while sz < n:
    sz *= 2

t = [0] * (sz * 2)

for i in range(n):
    t[sz + i] = a[i]

for i in range(sz - 1, 0, -1):
    t[i] = min(t[i * 2], t[i * 2 + 1])

for _ in range(q):
    op, x, y = map(int, input().split())

    if op == 1:
        x -= 1
        idx = (sz + x) // 2
        a[x] = y
        t[sz + x] = y
        while idx:
            t[idx] = min(t[idx * 2], t[idx * 2 + 1])
            idx //= 2

    else:
        res = 10000000000000
        l = sz + x - 1
        r = sz + y - 1
        while l <= r:
            if l & 1:
                res = min(t[l], res)
                l += 1
            if not (r & 1):
                res = min(res, t[r])
                r -= 1
            l >>= 1
            r >>= 1
        print(res)
