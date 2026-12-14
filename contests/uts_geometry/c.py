def main():
    x1, y1 = map(int, input().split())
    x2, y2 = map(int, input().split())
    x3, y3 = map(int, input().split())
    x, y = map(int, input().split())

    s = abs((x2 - x1) * (y3 - y1) - (x3 - x1) * (y2 - y1))
    ss = 0
    ss += abs((x1 - x) * (y2 - y) - (x2 - x) * (y1 - y))
    ss += abs((x2 - x) * (y3 - y) - (x3 - x) * (y2 - y))
    ss += abs((x3 - x) * (y1 - y) - (x1 - x) * (y3 - y))

    if s == ss:
        print("YES")
    else:
        print("NO")

main()
