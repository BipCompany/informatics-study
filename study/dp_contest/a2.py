n, k = map(int, input().split())

k -= 1

a = [0] * (n + 1)
a[0] = 1
for i in range(1, min(n + 1, k + 1)):
    a[i] = pow(2, i - 1, 1000000007)

for i in range(k + 1, n + 1):
    a[i] = (a[i - 1] * 2 - a[i - k - 1]) % 1000000007

# print(a)
print(a[-1])
