n, q = map(int, input().split())

a = [0] + list(map(int, input().split()))

t = [0] * (n + 1)
for i in range(n):
    idx = i + 1
    delta = a[idx] - a[idx - 1]
    t[idx] += delta
    par = idx + (idx & -idx)
    if par <= n:
        t[par] += t[idx]

for _ in range(q):
    op, *args = map(int, input().split())

    if op == 1:
        s = 0
        idx = args[0]

        while idx:
            s += t[idx]
            idx -= idx & -idx
        print(s)

    else:
        l = args[0]
        r = args[1] + 1
        x = args[2]

        while l <= n:
            t[l] += x
            l += l & -l
        while r <= n:
            t[r] -= x
            r += r & -r
