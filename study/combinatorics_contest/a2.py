t = int(input())

for i in range(t):
    a, n, p = map(int, input().split())
    print(pow(a, n, p))
