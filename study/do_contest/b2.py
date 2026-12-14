amount = int(input())
q = []

vals = set()
for _ in range(amount):
    t, x = map(int, input().split())
    if t == 1:
        vals.add(x)
    q.append((t, x))

vals = sorted(vals, reverse=True)
n = len(vals)
ord = {}
for i in range(n):
    ord[vals[i]] = i

sz = 1
while sz < n:
    sz <<= 1
tr = [0] * (sz * 2)

for t, x in q:
    if t == 1:
        idx = sz + ord[x]
        tr[idx] += 1
        idx >>= 1
        while idx:
            tr[idx] += 1
            idx >>= 1

    else:
        idx = 1
        cnt = 0
        while idx < sz:
            if cnt + tr[idx * 2] < x:
                cnt += tr[idx * 2]
                idx = idx * 2 + 1
            else:
                idx = idx * 2

        print(vals[idx - sz])
