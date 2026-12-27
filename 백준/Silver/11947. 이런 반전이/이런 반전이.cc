#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int t; cin >> t;
    while (t--) {
        ll n; cin >> n;
        ll t = 1;
        int d = (int)to_string(n).size();
        for (int i = 0; i < d - 1; i++) t *= 10;
        if (n >= 5 * t) cout << (5 * t) * (5 * t - 1) << '\n';
        else cout << n * (10 * t - 1 - n) << '\n';
    }

    return 0;
}