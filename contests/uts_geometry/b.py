x1, y1 = map(int, input().split())
x2, y2 = map(int, input().split())
x3, y3 = map(int, input().split())
x, y = map(int, input().split())



ka = (x1 - x2) * (y3 - y2) - (x3 - x2) * (y1 - y2)
k2 = (x1 - x2) * (y - y2) - (x - x2) * (y1 - y2)
k1 = (x3 - x2) * (y - y2) - (x - x2) * (y3 - y2)
# print(ka, k1, k2)
if (k1 * (-ka) >= 0) and (k2 * ka >= 0):
    print("YES")
else:
    print("NO")
