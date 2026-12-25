#include <bits/stdc++.h>
using namespace std;

const int MOD = 10007;

int fact(int n) {
    int res = 1;
    for (int i = 2; i <= n; i++) res = res * i % MOD;
    return res;
}

int power(int a, int b) {
    int res = 1;
    while (b) {
        if (b % 2) res = res * a % MOD;
        a = a * a % MOD;
        b /= 2;
    }
    return res;
}

int comb(int n, int r) {
    int res = fact(n);
    res = res * power(fact(r), MOD - 2) % MOD;
    res = res * power(fact(n - r), MOD - 2) % MOD;
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n; cin >> n;
    int ans = 0;
    for (int i = 1; i <= 13 && n - 4 * i >= 0; i++) {
        int term = comb(13, i) * comb(52 - 4 * i, n - 4 * i) % MOD;
        if (i % 2) ans = (ans + term) % MOD;
        else ans = (ans - term + MOD) % MOD;
    }

    cout << ans << '\n';
    return 0;
}