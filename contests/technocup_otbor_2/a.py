l, r = map(int, input().split())

x = 1
while x * 2 <= r - l:
    x <<= 1

print(x + 1, r - l - x + 1)
