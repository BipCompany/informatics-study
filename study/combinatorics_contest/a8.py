t = int(input())

fact = [1, 1]
for i in range(2, 1000001):
    fact.append((fact[-1] * i) % 1000000007)

reverse = []
for i in fact:
    reverse.append(pow(i, -1, 1000000007))

for _ in range(t):
    n, m = map(int, input().split())


    m = max(m, n - m)

    nfact = m
    for i in range(m + 1, n + 1):
        nfact = nfact * m % 1000000007

    c = nfact * reverse[n - m] % 1000000007

    print(c)
