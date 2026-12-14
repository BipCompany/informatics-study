n = int(input())

t = [0] * 500002

def sm(idx):
    s = 0
    while idx:
        s += t[idx]
        idx -= (idx & -idx)
    return s + 1

for q in range(n):
    op, a = input().split()
    a = int(a)

    if op == '+':
        delta = 1
    else:
        delta = -1

    idx = a
    while idx <= 500001:
        t[idx] += delta
        idx += (idx & -idx)

    l, r = 1, 500001
    while r - l > 1:
        m = l + (r - l) // 2
        s = sm(m - 1)
        if s >= m:
            l = m
        else:
            r = m

    print(sm(l))
