def sieve(n: int) -> list[int]:
  if n < 2:
    return []
  is_prime = [True] * (n + 1)
  is_prime[0] = is_prime[1] = False

  for p in range(2, int(n**0.5) + 1):
    if is_prime[p]:
      for multiple in range(p * p, n + 1, p):
        is_prime[multiple] = False

  return ''.join([str(i) for i, prime in enumerate(is_prime) if prime])


t = int(input())

q = []
mx = 0
for i in range(t):
    n, k = map(int, input().split())
    mx = max(mx, n)
    q.append((n, k))

s = sieve(mx)

for n, k in q:
