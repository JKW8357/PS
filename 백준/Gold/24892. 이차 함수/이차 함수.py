import sys
input = sys.stdin.readline

MOD = 10 ** 9 + 7

n = int(input())
a, b = map(int, input().split())

num = pow(b - a, 3, MOD) * (pow(n, 2, MOD) - 1) % MOD
denom = 6 * pow(n, 2, MOD) % MOD
ans = (num * pow(denom, MOD - 2, MOD)) % MOD

print(ans)