#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll MOD = (ll)1e9 + 7;

ll fact(ll n) {
    ll res = 1;
    for (ll i = 2; i <= n; i++) res = res * i % MOD;
    return res;
}

ll power(ll a, ll b) {
    ll res = 1;
    while (b) {
        if (b % 2) res = res * a % MOD;
        a = a * a % MOD;
        b /= 2;
    }
    return res;
}

ll comb(ll n, ll r) {
    ll res = fact(n);
    res = res * power(fact(r), MOD - 2) % MOD;
    res = res * power(fact(n - r), MOD - 2) % MOD;
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    ll n, m;
    cin >> n >> m;
    cout << comb(n, m) << '\n';

    return 0;
}