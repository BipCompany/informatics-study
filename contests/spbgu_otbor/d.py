import sys


def main():
    _, n = input().split()
    sz = int(n)
    ask = 0

    for line in sys.stdin:
        parts = line.split()
        if parts[0] == "end":
            break

        i, j = map(int, parts[1:])

        if ask == 0:
            fl, fr = i, j
            ans = "<"
        else:
            if ask == 1:
                piv_min = fl in (i, j)
                piv = fl if piv_min else fr

            l_small = (i == piv) if piv_min else (j == piv)
            ans = "<" if l_small else ">"

        print(ans, flush=True)

        ask += 1
        if ask == sz - 1:
            sz -= 1
            ask = 0


if __name__ == "__main__":
    main()
