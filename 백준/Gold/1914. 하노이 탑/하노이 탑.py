def solve(n, a, b):
    if n == 1:
        print(a, b)
        return
    
    c = 6 - (a + b)
    solve(n - 1, a, c)
    print(a, b)
    solve(n - 1, c, b)

n = int(input())
print(pow(2, n) - 1)
if n <= 20:
    solve(n, 1, 3)