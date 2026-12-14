import sys

input = sys.stdin.readline

n, k, d = map(int, input().split())

whole = n // k
rem = n % k

print(whole * 2 * max(0, (k + 1 - d) // 2) + 2 * max(0, (rem + 1 - d) // 2))
