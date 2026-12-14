n = int(input())

a = []
for i in range(n):
    l, r = map(int, input().split())
    a.append((l, r))

a.sort(key=lambda x: x[1])

prev = 0
ans = 0
for l, r in a:
    if l >= prev:
        ans += 1
        prev = r

print(ans)
