n = int(input())
a = list(map(int ,input().split()))
s = sum(a)

h1 = [0]
h2 = [0]
c1 = 1
c2 = 1
for i in range(n // 2):
    curc = c1
    for j in range(c1):
        h1.append(a[i] + h1[j])
        curc += 1
    c1 = curc

for i in range(n // 2, n):
    curc = c2
    for j in range(c2):
        h2.append(a[i] + h2[j])
        curc += 1
    c2 = curc

ans = float("inf")

h1.sort()
h2.sort()

r = c2 - 1
for l in range(c1):
    ans = min(ans, abs(s - 2 * h1[l] - 2 * h2[r]))
    while r >= 0 and 2 * h1[l] + 2 * h2[r] > s:
        r -= 1
        ans = min(ans, abs(s - 2 * h1[l] - 2 * h2[r]))

print(ans)
