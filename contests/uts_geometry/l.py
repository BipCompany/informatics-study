x1, y1 = map(int, input().split())
x2, y2 = map(int, input().split())

x, y = map(int, input().split())

cos1 = (x2 - x1) * (x - x1) + (y2 - y1) * (y - y1)
cos2 = (x1 - x2) * (x - x2) + (y1 - y2) * (y - y2)
if cos1 < 0 or cos2 < 0 or (x1 == x2 and y1 == y2):
    ln = min((x - x1) ** 2 + (y - y1) ** 2, (x - x2) ** 2 + (y - y2) ** 2)
    print(ln ** 0.5)
else:
    s = abs((x1 - x) * (y2 - y) - (x2 - x) * (y1 - y))
    ln = ((x1 - x2) ** 2 + (y1 - y2) ** 2) ** 0.5
    print(s / ln)
