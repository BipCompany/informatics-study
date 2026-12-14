n = int(input())
a = list(map(int, input().split()))

t = sum(a)
mx = max(a)

print(min(t // 2, t - mx))
