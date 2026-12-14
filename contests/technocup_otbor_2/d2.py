import sys


input = sys.stdin.readline


def main():
    n, q = map(int, input().split())
    s = input().strip()

    k = 5
    sz = 1
    while sz < n:
        sz <<= 1

    tr = [
        [1 << i for i in range(k)] for _ in range(2 * sz)
    ]

    t = [
        [1, 2],
        [1, 3],
        [4, -1],
        [-1, -1],
        [1, 3]
    ]

    for i in range(n):
        cur = int(s[i])
        for j in range(k):
            tr[sz + i][j] = 1 << j
            v = t[j][cur]
            if v != -1:
                tr[sz + i][j] ^= 1 << v

    def mul(a, b):
        res = [0] * k
        for i in range(k):
            x = a[i]
            while x:
                bit = x & -x
                j = bit.bit_length() - 1
                res[i] ^= b[j]
                x ^= bit
        return res

    for i in range(sz - 1, 0, -1):
        tr[i] = mul(tr[i * 2], tr[i * 2 + 1])

    def get(l, r):
        l += sz - 1
        r += sz

        a = [1 << i for i in range(k)]
        b = [1 << i for i in range(k)]

        while l < r:
            if l & 1:
                a = mul(a, tr[l])
                l += 1
            if r & 1:
                r -= 1
                b = mul(tr[r], b)

            l >>= 1
            r >>= 1

        res = mul(a, b)

        return res[0].bit_count() & 1

    for _ in range(q):
        l, r = map(int, input().split())
        print(get(l, r))


main()
