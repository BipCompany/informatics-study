from collections import Counter
from random import randrange


def main():
    n = int(input())
    a = [i for i in map(int, input().split())]
    if n == 1:
        print(a[0])
        return

    cnt = Counter(a)
    mxval, c = max(cnt.items(), key=lambda x: x[1])
    vals = sorted(cnt.keys())
    st = set(cnt.keys())
    m = len(st)

    if c >= n:
        print(f"{mxval} " * n)
        return

    for _ in range(40):
        l = randrange(m)
        r = randrange(m)
        if l == r:
            continue

        d = abs(vals[l] - vals[r])
        divs = set()
        for i in range(1, int(d ** 0.5) + 1):
            if d % i != 0:
                continue
            divs.add(i)
            divs.add(d // i)

        for div in divs:
            lw = vals[l]
            hi = vals[l]
            while lw - div in st:
                lw -= div
            while hi + div in st:
                hi += div
            if (hi - lw) // div + 1 >= n:
                print(*range(lw, lw + div * n, div))
                return


main()
