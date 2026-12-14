import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    pos = 0

    n = data[pos]; q = data[pos + 1]; pos += 2
    a = data[pos:pos + n]; pos += n

    sz = 1
    while sz < n:
        sz <<= 1

    do = [0] * (2 * sz)
    for i in range(n):
        do[sz + i] = a[i]
    for i in range(sz - 1, 0, -1):
        do[i] = do[i * 2] + do[i * 2 + 1]

    out = []

    for _ in range(q):
        op = data[pos]; x = data[pos + 1]; y = data[pos + 2]
        pos += 3

        if op == 1:
            x -= 1
            idx = sz + x
            delta = y - a[x]
            a[x] = y
            while idx:
                do[idx] += delta
                idx >>= 1
        else:
            x -= 1
            y -= 1
            # итеративный запрос суммы на [x, y]
            l = x + sz
            r = y + sz
            res = 0
            while l <= r:
                if l & 1:
                    res += do[l]
                    l += 1
                if not (r & 1):
                    res += do[r]
                    r -= 1
                l >>= 1
                r >>= 1
            out.append(str(res))

    sys.stdout.write("\n".join(out))

if __name__ == "__main__":
    main()
