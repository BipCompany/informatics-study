n, m = map(int, input().split())

a = [list(map(int, input().split())) for _ in range(n)]

t1 = 0
mh = [max(a[i]) for i in range(n)]

l = 0
r = n - 1
while l <= r:
    if mh[l] < mh[r]:
        t1 = max(t1 + 1, mh[l])
        l += 1
    else:
        t1 = max(t1 + 1, mh[r])
        r -= 1

t2 = 0
mv = [max([a[j][i] for j in range(n)]) for i in range(m)]

l = 0
r = m - 1
while l <= r:
    if mv[l] < mv[r]:
        t2 = max(t2 + 1, mv[l])
        l += 1
    else:
        t2 = max(t2 + 1, mv[r])
        r -= 1

print(min(t1, t2))
