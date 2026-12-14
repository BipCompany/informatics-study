def main():
    n = int(input())
    a = list(map(int, input().split()))
    dp = [0] * (n + 1)
    dp[0] = 1

    for i in range(n):
        cur = a[i]
        if i - cur >= 0 and dp[i - cur]:
            dp[i + 1] = 1
        if i + cur < n and dp[i]:
            dp[i + cur + 1] = 1

    if dp[-1]:
        print("YES")
    else:
        print("NO")


t = int(input())
for _ in range(t):
    main()
