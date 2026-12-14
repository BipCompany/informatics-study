n = int(input())

x = n % 6
if 7 * x > n:
    print(-1)
else:
    y = (n - 7 * x) // 6
    print(x + y)
    print(*[7 for _ in range(x)], *[6 for _ in range(y)])
