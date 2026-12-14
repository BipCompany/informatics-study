x1 = int(input())
y1 = int(input())
x2 = int(input())
y2 = int(input())
x3 = int(input())
y3 = int(input())
x4 = int(input())
y4 = int(input())

x1, x2 = min(x1, x2), max(x1, x2)
x3, x4 = min(x3, x4), max(x3, x4)
y1, y2 = min(y1, y2), max(y1, y2)
y3, y4 = min(y3, y4), max(y3, y4)

if (x1 >= x4) or (x2 <= x3) or (y1 >= y4) or (y2 <= y3):
    print(0)

else:
    xmn = max(x1, x3)
    xmx = min(x2, x4)
    ymn = max(y1, y3)
    ymx = min(y2, y4)

    print((ymx - ymn) * (xmx - xmn))
