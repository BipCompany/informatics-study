# a = [
#     int('1110111', 2),
#     int('0010010', 2),
#     int('1011101', 2),
#     int('1011011', 2),
#     int('0111010', 2),
#     int('1101011', 2),
#     int('1101111', 2),
#     int('1010010', 2),
#     int('1111111', 2),
#     int('1111011', 2)
# ]

a = [119, 18, 93, 91, 58, 107, 111, 82, 127, 123]

r = 1

n = int(input())
for i in range(n):
    vis = [0] * 10
    x = int(input(), 2)
    for i in range(10):
        for j in range(i + 1, 10):
            if a[i] & x == a[j] & x:
                vis[i] = 1
                vis[j] = 1
    c = 0
    for i in range(10):
        if not vis[i]:
            c += 1
    r *= c

print(r)
