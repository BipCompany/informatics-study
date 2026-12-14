n = int(input())

a = list(map(int, input().split()))
p = [0]

for i in range(n):
    p.append(p[-1] + a[i])

res = 0
for i in range(n - 2):
    for j in range(i + 1, n - 1):
        res = (res + a[i] * a[j] * (p[-1] - p[j + 1])) % 1000000007

print(res)
