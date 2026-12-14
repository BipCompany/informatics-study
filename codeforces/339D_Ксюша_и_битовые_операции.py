power, m = map(int, input().split())
n = 2 ** power

a = list(map(int, input().split()))

t = [0] * (n * 2)

for i in range(n):
    t[n + i] = a[i]

strt = not (power & 1)

for i in range(power - 1, -1, -1):
    vals = 2 ** i
    for j in range(vals):
        if strt == i & 1:
            t[vals + j] = t[(vals + j) * 2] | t[(vals + j) * 2 + 1]
        else:
            t[vals + j] = t[(vals + j) * 2] ^ t[(vals + j) * 2 + 1]

for _ in range(m):
    p, b = map(int, input().split())
    p -= 1

    idx = p + n
    t[idx] = b
    idx >>= 1
    for i in range(power - 1, -1, -1):
        if strt == i & 1:
            t[idx] = t[idx * 2] | t[idx * 2 + 1]
        else:
            t[idx] = t[idx * 2] ^ t[idx * 2 + 1]
        idx >>= 1

    print(t[1])
