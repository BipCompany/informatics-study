t = int(input())

for _ in range(t):
    n, p = map(int, input().split())
    if n == 0:
        print(1)
        continue

    print(pow(2, n - 1, p))
