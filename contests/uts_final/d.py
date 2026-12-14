def main():
    n = int(input())
    a = map(int, input().split())
    globalcnt = [0] * (n + 1)
    for i in a:
        globalcnt[i] += 1

    mxteams = 0
    for s in range(2, n * 2 + 1):
        curteams = 0
        cnt = globalcnt.copy()
        for i in range(1, min(n + 1, s)):
            if s - i > n:
                continue
            if i == s - i:
                curteams += cnt[i] // 2
                cnt[i] %= 2
            else:
                teams = min(cnt[i], cnt[s - i])
                curteams += teams
                cnt[i] -= teams
                cnt[s - i] -= teams
        mxteams = max(mxteams, curteams)

    print(mxteams)


t = int(input())
for _ in range(t):
    main()
