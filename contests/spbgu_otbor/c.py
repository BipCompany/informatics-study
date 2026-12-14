from math import gcd
import sys


def sieve(n):
    is_prime = bytearray(b'\x01') * (n + 1)
    is_prime[0:2] = b'\x00\x00'
    for i in range(2, int(n ** 0.5) + 1):
        if is_prime[i]:
            start = i * i
            is_prime[start:n + 1:i] = b'\x00' * (((n - start) // i) + 1)
    return [i for i in range(2, n + 1) if is_prime[i]]

primes = sieve(31623)
FACT_CACHE = {}
def factorize(n):
    if n in FACT_CACHE:
        return FACT_CACHE[n]

    orig = n
    res = {}

    for p in primes:
        if p * p > n:
            break
        if n % p == 0:
            e = 0
            while n % p == 0:
                n //= p
                e += 1
            res[p] = e

    if n > 1:
        res[n] = res.get(n, 0) + 1

    FACT_CACHE[orig] = res
    return res


ORDER_CACHE = {}

def order_mod_prime_power(q, e):
    key = (q, e)
    if key in ORDER_CACHE:
        return ORDER_CACHE[key]

    d = q - 1
    for r in factorize(q - 1):
        while d % r == 0 and pow(3, d // r, q) == 1:
            d //= r

    mod = q
    for _ in range(2, e + 1):
        mod *= q
        if pow(3, d, mod) != 1:
            d *= q

    ORDER_CACHE[key] = d
    return d


def crt(M, t0, m, r):
    g = gcd(M, m)
    if (r - t0) % g != 0:
        return (False, M, t0)

    if g == 1:
        k = ((r - t0) * pow(M, -1, m)) % m
    else:
        gM = M // g
        gm = m // g
        if gm == 1:
            k = 0
        else:
            k = ((r - t0) // g * pow(gM, -1, gm)) % gm

    t = t0 + M * k
    mod = M // g * m

    return (True, mod, t)

def main(p, a):
    if p == 2:
        print(0)
        return

    divs = factorize(p - 1)
    i = 0

    mod = 1
    t = 0
    for q, e in divs.items():
        if q == 3:
            print(-1)
            return
        if q == 2:
            if e > 2:
                print(-1)
                return
            elif e == 1:
                continue
            else:
                ok, mod, t = crt(mod, t, 2, 1)
                if not ok:
                    print(-1)
                    return
                continue

        d = order_mod_prime_power(q, e)

        if d & 1 == 1:
            print(-1)
            return
        else:
            ok, mod, t = crt(mod, t, d, d // 2)
            if not ok:
                print(-1)
                return

    print(t)



data = sys.stdin.readlines()
for i in data:
    main(*map(int, i.split()))
