#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef __int128 i128;

i128 parse(const string& s) {
    size_t pos = s.find('.');

    i128 integer = stoll(s.substr(0, pos));
    i128 decimal = stoll(s.substr(pos + 1));
    if (integer < 0) decimal *= -1;
    
    i128 res = integer * 1000 + decimal;
    return res;
}

bool solve(i128 l, i128 n, i128 x, i128 y) {
    if (x < 0 || x > n || y < 0 || y > n) return false;
    if (l == 0) return true;

    i128 m = n / 3;
    if (x > m && x < 2 * m && y > m && y < 2 * m) return false;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (i == 1 && j == 1) continue;
            if (solve(l - 1, m, x - m * i, y - m * j)) return true;
        }
    }

    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int t; cin >> t;
    while (t--) {
        ll a, b, l, k; string dp, dq;
        cin >> a >> b >> l >> k >> dp >> dq;

        i128 n = 1000;
        for (int i = 1; i <= k; i++) n *= 3;
        i128 p = parse(dp) - a * 1000;
        i128 q = parse(dq) - b * 1000;

        cout << (int)solve(l, n, p, q) << '\n';
    }

    return 0;
}