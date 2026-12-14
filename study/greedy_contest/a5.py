def main():
    n = int(input())

    arr = []
    a = list(map(int, input().split()))
    b = list(map(int, input().split()))
    for i in range(n):
        arr.append((b[i] + a[i], b[i], a[i], i + 1))

    arr.sort(reverse=True)

    t = 0
    max_t = 10000000000
    res = []
    for i in range(n):
        sm, b, a, idx = arr[i]
        t += a
        if t >= max_t:
            print(-1)
            return
        max_t = min(max_t, t + b)
        res.append(idx)

    print(*res)

main()
