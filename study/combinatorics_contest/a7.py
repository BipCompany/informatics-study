n, m = map(int, input().split())

fact = [1, 1]
for i in range(2, n + 1):
    fact.append((fact[-1] * i) % 1000000007)

reverse = []
for i in fact:
    reverse.append(pow(i, -1, 1000000007))


res = 0
for i in range(m, n + 1):
    c = fact[n] * reverse[i] % 1000000007
    c = c * reverse[n - i] % 1000000007
    res = (res + c) % 1000000007

print(res)
