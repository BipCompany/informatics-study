def main():
    n = int(input())

    a = list(map(int, input().split()))
    st = set(a)

    if len(st) == 1:
        print(-1)
        return

    s = sum(a)
    if s % n != 0 or (s // n) not in st:
        print(n)
        return

    print(n - 1)

main()
