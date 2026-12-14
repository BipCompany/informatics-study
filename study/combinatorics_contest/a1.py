t = int(input())

for i in range(t):
    a, p = map(int, input().split())

    print(pow(a, -1, p))
