x, y, z = map(int, input().split())

s1, c1, s2, c2 = map(int, input().split())

a, b = map(int, input().split())

res = 1000000000000000000
door = a * b
wallsx = 2 * x * z
wallsy = 2 * y * z
if wallsx - door <= s1 and wallsy <= s2 and a <= x:
    res = min(res, (wallsx - door) * c1 + wallsy * c2)
if wallsx <= s1 and wallsy - door <= s2 and a <= y:
    res = min(res, wallsx * c1 + (wallsy - door) * c2)
if wallsx - door <= s2 and wallsy <= s1 and a <= x:
    res = min(res, (wallsx - door) * c2 + wallsy * c1)
if wallsx <= s2 and wallsy - door <= s1 and a <= y:
    res = min(res, wallsx * c2 + (wallsy - door) * c1)
if wallsx + wallsy - door <= s1 and (a <= x or a <= y):
    res = min(res, (wallsx + wallsy - door) * c1)
if wallsx + wallsy - door <= s2 and (a <= x or a <= y):
    res = min(res, (wallsx + wallsy - door) * c2)

if b > z:
    res = 1000000000000000000

if res == 1000000000000000000:
    print(-1)
else:
    print(res)
