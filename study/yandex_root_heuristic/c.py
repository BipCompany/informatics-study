import sys

input = sys.stdin.readline
ROOT = 333

def main():
    n, m = map(int, input().split())
    arr = list(map(int, input().split()))

    g = [[] for _ in range(n)]
    cnt = [0] * n

    ans = 0

    for i in range(m):
        a, b = map(int, input().split())
        a -= 1
        b -= 1
        g[a].append(b)
        g[b].append(a)

        cnt[a] += 1
        cnt[b] += 1

        if arr[a] != arr[b]:
            ans += 1

    heavy_g = [[] for _ in range(n)]
    heavy_neighbours = {}
    for i in range(n):
        if cnt[i] <= ROOT:
            continue

        heavy_neighbours[i] = [0] * 100005
        for j in g[i]:
            heavy_g[j].append(i)
            heavy_neighbours[i][arr[j]] += 1

    q = int(input())
    for _ in range(q):
        v, x = map(int, input().split())
        v -= 1
        cur = arr[v]

        if cnt[v] <= ROOT:
            for u in g[v]:
                if arr[u] == cur:
                    ans += 1
                if arr[u] == x:
                    ans -= 1

        else:
            ans += heavy_neighbours[v][cur]
            ans -= heavy_neighbours[v][x]

        arr[v] = x
        for u in heavy_g[v]:
            heavy_neighbours[u][cur] -= 1
            heavy_neighbours[u][x] += 1

        print(ans)

main()
