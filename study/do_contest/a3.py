n = int(input())
a = list(map(int, input().split()))

sz = 1
while sz < n:
    sz *= 2

t = [0] * (sz * 2)

ans = []
for i in range(n):
    cur = a[i] - 1

    res = 0
    l = sz
    r = sz + cur
    while l <= r:
        if l & 1:
            res += t[l]
            l += 1
        if not (r & 1):
            res += t[r]
            r -= 1
        l >>= 1
        r >>= 1
    ans.append(res)

    idx = sz + cur
    while idx:
        t[idx] += 1
        idx //= 2

print(*ans)
