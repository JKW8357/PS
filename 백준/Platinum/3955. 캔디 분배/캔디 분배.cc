#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using tup = tuple<ll, ll, ll>;
ll MX = (ll)1e9;

tup extGCD(ll a, ll b) {
    if (b == 0) return { abs(a), a < 0 ? -1 : 1, 0 };
    auto [g, x, y] = extGCD(b, a % b);
    return { g, y, x - (a / b) * y };
}

bool check(ll k, ll& x, ll c, ll& y, ll g) {
    if (g != 1) return false;
    while (x <= 0 || y <= 0) {
        x += c;
        y += k;
    }
    return y <= MX;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int t; cin >> t;
    while (t--) {
        ll k, c;
        cin >> k >> c;
        auto [g, x, y] = extGCD(-k, c);
        if (check(k, x, c, y, g)) cout << y << '\n';
        else cout << "IMPOSSIBLE\n";
    }

    return 0;
}