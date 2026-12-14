n = int(input())

s = 0
ms = 0
for i in map(int, input().split()):
    if i > 0:
        s += i
    else:
        ms -= i

print(max(s, ms))
