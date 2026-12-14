n = int(input())
a = map(int, input().split())

rems = [0, 0, 0]

for i in a:
    rems[i % 3] += 1

print(rems[2] * rems[1] + (rems[0] * (rems[0] - 1)) // 2)
