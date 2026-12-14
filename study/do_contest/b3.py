n, q = map(int, input().split())

a = list(map(int, input().split()))

sz = 1
while sz < n:
    sz <<= 1

t = [0] * (2 * sz)

for i in range(n):
    t[sz + i] = a[i]
for i in range(sz - 1, 0, -1):
    t[i] = max(t[i * 2], t[i * 2 + 1])

for _ in range(q):
    op, i, x = map(int, input().split())

    if op == 1:
        idx = sz + i - 1
        t[idx] = x
        idx >>= 1
        while idx:
            t[idx] = max(t[idx * 2], t[idx * 2 + 1])
            idx >>= 1

    else:
        idx = sz + i - 1

        if t[idx] >= x:
            print(i)
            continue

        ans = -1
        while idx > 1:
            if idx & 1 == 0 and t[idx + 1] >= x:
                idx += 1

                while idx < sz:
                    idx *= 2
                    if t[idx] < x:
                        idx += 1

                ans = idx - sz + 1
                break
            idx >>= 1

        print(ans)
