import sys, pprint


def solve(s):
    n = len(s)

    mt = [[0] * (n + 1) for _ in range(n)]
    mt[0][0] = 1
    for i in range(1, n):
        for j in range(n):
            mt[i][j] = pow(i, j, 29)

    for i in range(n):
        mt[i][n] = ord(s[i]) - ord('a')

    for i in range(n):
        base = mt[i][i]
        inv = pow(base, -1, 29)

        for j in range(i + 1, n + 1):
            mt[i][j] = mt[i][j] * inv % 29

        for j in range(i + 1, n):
            mul = mt[j][i]
            mt[j][i] = 0
            for k in range(i + 1, n + 1):
                mt[j][k] = (mt[j][k] - mt[i][k] * mul) % 29

    res = []

    for i in range(n - 1, -1, -1):
        ai = mt[i][n]
        res.append(ai)
        for j in range(i - 1, -1, -1):
            mt[j][n] = (mt[j][n] - mt[j][i] * ai) % 29

    print(*res[::-1])


data = sys.stdin.readlines()
for i in data:
    solve(i.strip())

# solve(input())
