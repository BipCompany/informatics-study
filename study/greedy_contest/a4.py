n = int(input())

a = list(map(int, input().split()))

suf = [0] * n
suf[n - 1] = a[n - 1]
for i in range(n - 2, -1, -1):
    suf[i] = max(a[i], suf[i + 1])

print(sum(suf))
