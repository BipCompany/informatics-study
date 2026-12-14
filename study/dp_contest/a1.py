n = int(input())

MOD = 1000000007
if n == 0 or n == 1:
    print(1)
else:
    f = 1
    l = 1
    for i in range(n - 1):
        f, l = l, (f + l) % MOD
    print(l)
