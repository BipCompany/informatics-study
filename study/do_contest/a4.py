from math import gcd


n, q = map(int, input().split())

a = list(map(int, input().split()))

sz = 1
while sz < n:
    sz <<= 1

t = [0] * (sz * 2)

for i in range(n):
    t[sz + i] = a[i]

for i in range(sz - 1, 0, -1):
    t[i] = gcd(t[i * 2], t[i * 2 + 1])

for _ in range(q):
    op, *args = map(int, input().split())

    if op == 1:
        idx = args[0] + sz - 1
        x = args[1]

        t[idx] = x
        idx //= 2

        while idx:
            t[idx] = gcd(t[idx * 2], t[idx * 2 + 1])
            idx >>= 1

    else:
        l = args[0] + sz - 1
        r = args[1] + sz - 1
        k = args[2]

        f = True
        while l <= r:
            if l & 1:
                if t[l] % k != 0:
                    f = False
                    break
                l += 1
            if not (r & 1):
                if t[r] % k != 0:
                    f = False
                    break
                r -= 1
            l >>= 1
            r >>= 1

        print("YES" if f else "NO")
