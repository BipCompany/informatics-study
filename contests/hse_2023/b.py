from collections import Counter


n, q = map(int, input().split())

a = Counter(map(int, input().split()))
b = sorted(a.keys())
queries = map(int, input().split())

search = [0]
search_val = [b[0]]
for i in range(len(b) - 1):
    search.append((b[i + 1] - b[i]) * a[b[i]] + search[-1])
    a[b[i + 1]] += a[b[i]]
    search_val.append(b[i + 1])


# print(search)
# print(search_val)

res = []
for x in queries:
    l = 0
    r = len(b)

    while r - l > 1:
        m = l + (r - l) // 2
        if search[m] <= x:
            l = m
        else:
            r = m
    res.append(search_val[l] + (x - search[l]) // a[search_val[l]])

print(*res)
