import sys


input = sys.stdin.readline


MOD = 998244353
MX = 100020

fact = [1] * MX
inv_fact = [1] * MX

def precomp():
    for i in range(1, MX):
        fact[i] = (fact[i- 1] * i) % MOD

    inv_fact[MX - 1] = pow(fact[MX - 1], MOD - 2, MOD)
    for i in range(MX - 2, -1, -1):
        inv_fact[i] = (inv_fact[i + 1] * (i + 1)) % MOD

def comb(n, k):
    if k < 0 or k > n:
        return 0

    return fact[n] * inv_fact[k] % MOD * inv_fact[n - k] % MOD

def count_good(a, b):
    l1 = len(a)
    l2 = len(b)

    if a == "0" or l1 < l2:
        return 0

    mx = int(b[0])
    ans = 1 if l1 > l2 else 0

    for x in range(l2 + 1, l1):
        rem = x - l2
        ans = (ans + comb(rem + mx - 1, rem)) % MOD

    rem_pref = l1 - l2
    f = True
    prev = 1

    for i in range(rem_pref):
        fin = int(a[i])
        st = prev

        if fin > st:
            r = rem_pref - 1 - i
            hi = min(fin - 1, mx)
            if hi >= st:
                ways = (comb(r + mx - st + 1, r + 1) - comb(r + mx - hi, r + 1)) % MOD
                ans = (ans + ways) % MOD

        if fin >= st and fin <= mx:
            prev = fin
        else:
            f = False
            break

    if f and prev <= mx and b <= a[rem_pref:]:
        ans = (ans + 1) % MOD

    return ans

def decr(s):
    if s == "0":
        return "0"
    a = list(s)
    i = len(a) - 1
    while i >= 0 and a[i] == "0":
        a[i] = "9"
        i -= 1
    if i >= 0:
        a[i] = chr(ord(a[i]) - 1)

    res = "".join(a).lstrip("0")

    return res if res else "0"

def main():
    r = input().strip()

    ans = count_good(decr(r), "9")
    for i in range(1, 10):
        ans = (ans + count_good(r, str(i) + str(i))) % MOD

    print(ans)

t = int(input())
precomp()
for _ in range(t):
    main()
