from random import randrange


n = int(input())

a = list(map(int, input().split()))

for k in range(1, n + 1):
    for _ in range(1000):
        l = randrange(n)
        r = randrange(n)
        if l == r:
            continue

        if abs(a[r] - a[l] == k):
            print(min(l, r) + 1, max(l, r) + 1)
            break
    else:
        print(-1)
