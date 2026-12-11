import sys
input = sys.stdin.readline

def is_prime(n):
    i = 2
    while i * i <= n:
        if n % i == 0:
            return False
        i += 1
    return True

while True:
    p, a = map(int, input().split())
    if p == 0 and a == 0:
        break
    print('yes' if not is_prime(p) and pow(a, p, p) == a else 'no')