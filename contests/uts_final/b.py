def main():
    input()
    xa, ya = map(int, input().split())
    xb, yb = map(int, input().split())
    xf, yf = map(int, input().split())

    if xa != xb and ya != yb:
        print(abs(xa - xb) + abs(ya - yb))
        return
    if (xf < xa and xf < xb) or (xf > xa and xf > xb) or (yf > ya and yf > yb) or (yf < ya and yf < yb):
        print(abs(xa - xb) + abs(ya - yb))
        return

    print(abs(xa - xb) + abs(ya - yb) + 2)

t = int(input())
for _ in range(t):
    main()
