import sys

input = sys.stdin.readline

n = int(input())
a = list(map(int, input().split()))

rpref = [0] * n
for j in range(n - 2, -1, -1):
    rpref[j] = max(abs(a[j] - a[j + 1]), rpref[j + 1])

lpref = 0

ans = 10000000000
for i in range(1, n - 1):
    removed = abs(a[i - 1] - a[i + 1])
    ans = min(ans, max(lpref, rpref[i + 1], removed))
    lpref = max(abs(a[i] - a[i - 1]), lpref)

print(ans)
