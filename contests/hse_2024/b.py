def main():
    n, h, k, s = map(int, input().split())
    a = []
    for i in range(n):
        l, r = map(int, input().split())
        a.append((l, r))

    lo, hi = s, s
    for i in range(1, n):
        l, r = a[i]
        nlo = lo
        nhi = hi
        if l < lo - 1:
            nlo = lo - 1
        else:
            nlo = lo + ((l - lo) // (k + 1) + 1) * (k + 1)
        if nhi + k + 1 < r:
            nhi = hi + k
        elif nhi >= r:
            nhi = nlo + ((r - nlo) // (k + 1)) * (k + 1)

        print(nlo, nhi)
        if lo + k < nlo or hi - 1 > nhi:
            print("NO")
            return

        lo = nlo
        hi = nhi

    print("YES")


t = int(input())
for _ in range(t):
    print()
    main()
