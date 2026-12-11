import sys
input = sys.stdin.readline

MOD = 10 ** 9 + 7

def factorial(n):
    res = 1
    for i in range(2, n + 1):
        res = res * i % MOD
    return res

n, r = map(int, input().split())
num = factorial(n)
denom = factorial(r) * factorial(n - r) % MOD
ans = num * pow(denom, MOD - 2, MOD) % MOD
print(ans)