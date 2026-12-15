#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using tup = tuple<ll, ll, ll>;

tup extGCD(ll a, ll b) {
    if (b == 0) return { abs(a), a < 0 ? -1 : 1, 0 };
    auto [g, x, y] = extGCD(b, a % b);
    return { g, y, x - (a / b) * y };
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    ll n, a;
    cin >> n >> a;

    auto [g, x, y] = extGCD(a, n);
    cout << n - a << ' ' << (g == 1 ? (x % n + n) % n : -1) << '\n';

    return 0;
}