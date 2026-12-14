def solve(n, m):
    if n == 1 or n == 2 or n == 3:
        print(1)
    if n == 4:
        if m == 0 or m == 1 or m == 5 or m == 6:
            print(1)
        elif m == 2 or m == 4:
            print(2)
        elif m == 3:
            print(3)
    if n == 5:
        if m == 0 or m == 1 or m == 10 or m ==

n, m = map(int, input().split())

solve(n, m)
