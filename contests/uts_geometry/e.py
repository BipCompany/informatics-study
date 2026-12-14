def main():
    x1, y1 = map(int, input().split())
    x2, y2 = map(int, input().split())
    x, y = map(int, input().split())

    if (x - x1) * (y2 - y1) - (x2 - x1) * (y - y1) != 0:
        print("NO")
        return

    r1 = (x1 - x) ** 2 + (y1 - y) ** 2
    r2 = (x2 - x) ** 2 + (y2 - y) ** 2
    r = (x1 - x2) ** 2 + (y1 - y2) ** 2
    if r >= max(r1, r2):
        print("YES")
    else:
        print("NO")

main()
