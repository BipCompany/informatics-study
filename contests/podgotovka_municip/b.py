m, n = map(int, input().split())

mx = m + 2 * (n - 1)

arr = [1]
cur = 1
while cur < m:
    cur += 2
    arr.append(cur)

for i in range(n):
    for j in arr:
        dots = (mx - j) // 2
        print('.' * dots, '*' * j, '.' * dots, sep='')
    arr.append(arr[-1] + 2)
