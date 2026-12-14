n = int(input())

a = list(map(int, input().split()))

pref = [0]
for i in range(n):
    pref.append(pref[-1] + a[i])


for i in range(1, n - 1):
    l = i
    r = n

    while r - l > 1:
        m =
