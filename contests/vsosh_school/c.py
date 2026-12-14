n = int(input())
t = int(input())

k = []
for i in range(n):
    k.append(int(input()))

k.sort()

l = 0
r = 0

s = 0
for i in range(n):
    while l > 0 and k[i] - k[l] <= t:
        l -= 1
    while r < n - 1 and k[r] - k[i] <= t:
        r += 1
    while l < i and k[i] - k[l] > t:
        l += 1
    while r > i and k[r] - k[i] > t:
        r -= 1

    if k[i] - k[l] > t:
        l += 1
    if k[r] - k[i] > t:
        r -= 1

    if l == i and r == i:
        continue
    if l == 0 and r == n - 1 and k[i] - k[l] <= t and k[r] - k[i] <= t:
        continue

    s += (r - l) * (l + n - 1 - r)

print(s)
