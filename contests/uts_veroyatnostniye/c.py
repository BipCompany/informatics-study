from random import randrange


def solve():
    n = int(input())

    if n == 2:
        print("YES")
        return
    if not n & 1:
        print("NO")
        return


    p = n - 1
    c = 0
    while p & 1 == 0:
        p //= 2
        c += 1
    for _ in range(10):
        a = randrange(1, n - 1)
        x = pow(a, p, n)
        if x == 1 or x == n - 1:
            continue
        else:
            f = False
            for _ in range(c - 1):
                x = pow(x, 2, n)
                if x == n - 1:
                    f = True
                    break
            if not f:
                print("NO")
                return

    print("YES")


t = int(input())
for _ in range(t):
    solve()
