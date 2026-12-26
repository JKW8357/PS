#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll MX = (ll)(INT_MAX);

set<ll> s;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    ll n; cin >> n;
    ll cnt = 0, p = 1;
    ll last = 0, preGcd = 0;

    while (cnt < n) {
        for (ll i = 1; i <= n && cnt < n; i++) {
            ll num = p * i * (i + 1);
            if (num > MX) break;
            if (s.count(num)) continue;

            if (last != 0) {
                ll g = gcd(last, num);
                if (g == preGcd) continue;
                preGcd = g;
            }

            cout << num << ' ';
            s.insert(num);
            last = num;
            cnt++;
        }
        p++;
    }

    return 0;
}