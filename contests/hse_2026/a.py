def main():
    n = int(input())
    c0 = 0
    c1 = 0
    c2 = 0
    for i in map(int, input().split()):
        if i % 3 == 0:
            c0 = 1
        elif i % 3 == 1:
            c1 += 1
        else:
            c2 += 1
    print(c0 + c1 + c2 - min(c1, c2))


t = int(input())
for _ in range(t):
    main()
