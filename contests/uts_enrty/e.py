R, d = map(int, input().split())

n = int(input())

c = 0
for i in range(n):
    x, y, r = map(int, input().split())

    l = (x * x + y * y) ** 0.5
    inner = l - r
    outer = l + r
    if (l >= (R - d) and l <= R) and (inner >= (R - d) and inner <= R) and (outer >= (R - d) and outer <= R):
        c += 1

print(c)
