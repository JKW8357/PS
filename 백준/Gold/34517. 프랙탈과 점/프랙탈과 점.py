import sys
input = sys.stdin.readline

def parse(s):
    integer, decimal = map(int, s.split('.'))
    
    if integer < 0:
        decimal *= -1
    
    res = integer * 1000 + decimal
    return res

def solve(lv, n, x, y):
    if not (0 <= x <= n and 0 <= y <= n):
        return False
    
    if lv == 0:
        return True
    
    m = n // 3
    if (m < x < 2 * m and m < y < 2 * m):
        return False
    
    for i in range(3):
        for j in range(3):
            if i == 1 and j == 1:
                continue
            if solve(lv - 1, m, x - m * i, y - m * j):
                return True

    return False

for _ in range(int(input())):
    a, b, lv, k, p, q = input().strip().split()
    
    a = int(a) * 1000
    b = int(b) * 1000
    lv = int(lv)
    n = 3 ** int(k) * 1000
    np = parse(p) - a
    nq = parse(q) - b
    
    print(int(solve(lv, n, np, nq)))