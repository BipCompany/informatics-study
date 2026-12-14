n = int(input())
a = list(map(int, input().split()))
b = list(map(int, input().split()))
c = [a[i] - b[i] for i in range(n)]

c.sort(reverse=True)

r = n - 1
l = 0
s = 0
while r - l >= 1:
    while l != r and c[l] + c[r] <= 0:
        r -= 1
    s += r - l
    l += 1
print(s)
