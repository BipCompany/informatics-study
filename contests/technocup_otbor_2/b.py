import sys

input = sys.stdin.readline

def prime(n):
    if n < 3 or n % 2 == 0:
        return False

    if n in (3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37):
        return True

    for p in (3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37):
        if n % p == 0:
            return False

    d = n - 1
    s = 0
    while d % 2 == 0:
        d //= 2
        s += 1

    for a in (2, 3, 5, 7, 11):
        if a >= n:
            break
        x = pow(a, d, n)
        if x == 1 or x == n - 1:
            continue
        for _ in range(s - 1):
            x = pow(x, 2, n)
            if x == n - 1:
                break
        else:
            return False
    return True

def fits(n):
    return n == 4 or prime(n)

def main():
    n = int(input())

    if fits(n):
        print(n)
        return

    d = 1
    while True:
        if fits(n + d):
            print(n + d)
            return
        if n - d >= 1 and fits(n - d):
            print(n - d)
            return
        d += 1


t = int(input())
for _ in range(t):
    main()
