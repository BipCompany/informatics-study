from bisect import bisect_right

f = open("prices.in")
fin = open("prices.out", "w")

input = f.readline

n, p = map(int, input().split())

a = list(map(int, input().split()))
orig = {}
for i in range(len(a)):
    if a[i] in orig:
        orig[a[i]].append(i + 1)
    else:
        orig[a[i]] = [i + 1]

a.sort()

ans = abs(a[1] / a[0] - p)
args = (a[0], a[1])
for i in range(n):
    cur = a[i]
    need = cur * p

    idx = bisect_right(a, need)

    if idx < n and idx != i and ans > abs(a[idx] / a[i] - p):
        ans = abs(a[idx] / a[i] - p)
        args = (a[i], a[idx])
    if idx + 1 < n and idx + 1 != i and ans > abs(a[idx + 1] / a[i] - p):
        ans = abs(a[idx + 1] / a[i] - p)
        args = (a[i], a[idx + 1])
    if idx - 1 < n and idx - 1 != i and ans > abs(a[idx - 1] / a[i] - p):
        ans = abs(a[idx - 1] / a[i] - p)
        args = (a[i], a[idx - 1])

if args[0] == args[1]:
    print(orig[args[0]][0], orig[args[0]][1], file=fin)
else:
    print(orig[args[1]][0], orig[args[0]][0], file=fin)
