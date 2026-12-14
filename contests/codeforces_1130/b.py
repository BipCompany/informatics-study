def solve():
    n = int(input())
    a = [[1 if i == 'f' else 0 for i in input()] for _ in range(2)]
    for i in range(n - 1):
        if a[0][i]:
            if a[0][i + 1]:
                a[i][i] = 0
                a[]


t = int(input())
for _ in range(t):
    solve()
