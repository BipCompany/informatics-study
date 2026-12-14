n = int(input())


dp0 = [0] * n
dp1 = [0] * n
dp11 = [0] * n
dp0[0] = 1
dp1[0] = 1
MOD = 1000000007

for i in range(1, n):
    dp0[i], dp1[i], dp11[i] = (dp0[i - 1] + dp1[i - 1]) % MOD, dp0[i - 1], (dp11[i - 1] + dp1[i - 1]) % MOD

print((dp0[-1] + dp1[-1] + dp11[-1]) % MOD)
