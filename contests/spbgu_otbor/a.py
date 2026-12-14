import sys


a = map(int, sys.stdin.readlines())
# a = [int(input())]

for i in a:
    orgigin = i
    s = set()
    s.add(i)
    if i % 3 == 2:
        print(-1)
        continue
    if i % 3 == 0:
        i //= 3
    else:
        i = 2 * i + 1
    c = 1
    while True:
        s.add(i)
        if i % 3 == 0:
            i //= 3
        else:
            i = 2 * i + 1
        c += 1
        if i % 3 == 2:
            c = -1
            break
        if i in s:
            break
    print(c)
