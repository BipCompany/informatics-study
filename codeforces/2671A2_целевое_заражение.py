def main():
    n, m, k = map(int, input().split())

    a = []
    for _ in range(n):
        l, r = map(int, input().split())
        a.append((l, r))

    a.sort()

    si = 0
    ei = 0
    sin = False
    ein = False
    lst = a[-1][-1] + 1
    s = 0

    l = 1
    r = 0
    while r < m - 1:
        r += 1
        if


t = int(input())
for _ in range(t):
    main()
