q = int(input())

n = 200005
sz = 262144
# n = 14
# sz = 16
while sz < n:
    sz *= 2

cnt = [0] * n
t = [0] * (sz * 2)
for i in range(sz):
    t[sz + i] = i
for i in range(sz - 1, 0, -1):
    t[i] = min(t[i * 2], t[i * 2 + 1])

for _ in range(q):
    op, x = map(int, input().split())

    if op == 1:
        if cnt[x] == 0:
            idx = sz + x
            t[idx] = 200001
            idx >>= 1
            while idx:
                t[idx] = min(t[idx * 2], t[idx * 2 + 1])
                idx >>= 1
        cnt[x] += 1

    else:
        if cnt[x] == 1:
            idx = sz + x
            t[idx] = x
            idx >>= 1
            while idx:
                t[idx] = min(t[idx * 2], t[idx * 2 + 1])
                idx >>= 1

        cnt[x] -= 1

    print(t[1])
