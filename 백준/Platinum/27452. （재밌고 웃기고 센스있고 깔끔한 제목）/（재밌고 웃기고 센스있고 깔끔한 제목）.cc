#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const ll MN = 86;
ll len[90];

char solve(ll n, ll k) {
    if (n > MN) {
        ll p = n % 2 ? MN - 1 : MN;
        ll cnt = (n - p) / 2;
        if (k <= cnt) return '(';
        return solve(p, k - cnt);
    }

    if (n <= 2) return (k == 1 ? '(' : ')');
    if (k == 1) return '(';
    else if (k >= 2 && k <= len[n - 2] + 1) return solve(n - 2, k - 1);
    else if (k >= len[n - 2] + 2 && k <= len[n] - 1) return solve(n - 1, k - len[n - 2] - 1);
    return ')';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    len[1] = 2, len[2] = 2;
    for (int i = 3; i <= MN; i++)
        len[i] = len[i - 2] + len[i - 1] + 2;

    int t; cin >> t;
    while (t--) {
        ll n, k;
        cin >> n >> k;
        cout << ((n > MN || len[n] >= k) ? solve(n, k) : '0') << '\n';
    }

    return 0;
}