t, k = map(int, input().split())

vals = [0] * 100005
vals[0] = 1

for i in range(1, 100001):
    vals[i] = vals[i - 1]
    if i >= k:
        vals[i] = (vals[i] + vals[i - k]) % 1000000007

# print(*vals[0:100])

pref = [0] * 100005
for i in range(1, 100001):
    pref[i] = (pref[i - 1] + vals[i]) % 1000000007

for _ in range(t):
    a, b = map(int, input().split())
    print((pref[b] - pref[a - 1]) % 1000000007)
