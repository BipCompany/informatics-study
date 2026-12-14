import sys

input = sys.stdin.readline


def lower(a):
    st = []
    for x, y in sorted(a):
        while len(st) >= 2:
            x1, y1 = st[-2]
            x2, y2 = st[-1]
            if (x2 - x1) * (y - y2) > (y2 - y1) * (x - x2):
                break
            st.pop()
        st.append((x, y))
    return st


def solve(a, b):
    a = lower(a)
    b = lower(b)
    i = j = 0
    ans = 0

    while True:
        x = a[i][0] + b[j][0]
        y = a[i][1] + b[j][1]
        ans = max(ans, x * x + y * y)

        if i + 1 == len(a):
            if j + 1 == len(b):
                return ans
            j += 1
        elif j + 1 == len(b):
            i += 1
        else:
            dx1 = a[i + 1][0] - a[i][0]
            dy1 = a[i + 1][1] - a[i][1]
            dx2 = b[j + 1][0] - b[j][0]
            dy2 = b[j + 1][1] - b[j][1]

            if dy1 * dx2 <= dy2 * dx1:
                i += 1
            else:
                j += 1


n, m = map(int, input().split())
a = []
b = []

for _ in range(n):
    x, y = map(int, input().split())
    a.append((x, y))

for _ in range(m):
    x, y = map(int, input().split())
    b.append((-x, -y))

ans = solve(a, b)
a = [(-x, -y) for x, y in a]
b = [(-x, -y) for x, y in b]
print(max(ans, solve(a, b)))
