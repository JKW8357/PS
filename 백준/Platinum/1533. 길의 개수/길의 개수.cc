#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef vector<vector<ll>> matrix;
const ll MOD = (ll)(1e6 + 3);

matrix operator * (const matrix& m1, const matrix& m2) {
    int n = (int)m1.size();
    int l = (int)m1[0].size();
    int m = (int)m2[0].size();

    matrix res(n, vector<ll>(m, 0));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            for (int k = 0; k < l; k++)
                res[i][j] = (res[i][j] + m1[i][k] * m2[k][j]) % MOD;

    return res;
}

matrix power(const matrix& m, ll p) {
    int n = (int)m.size();
    matrix tmp(m);
    matrix res(n, vector<ll>(n, 0));
    for (int i = 0; i < n; i++) res[i][i] = 1;

    while (p) {
        if (p % 2) {
            res = res * tmp;
            p -= 1;
        }
        tmp = tmp * tmp;
        p /= 2;
    }

    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    ll n, s, e, t;
    cin >> n >> s >> e >> t;
    s--; e--;

    matrix adj(5 * n, vector<ll>(5 * n, 0));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            char c; cin >> c;
            int d = c - '0';
            for (int k = 0; k <= d - 2; k++) adj[5 * i + k][5 * i + k + 1] = 1;
            if (d > 0) adj[5 * i + d - 1][5 * j] = 1;
        }
    }

    matrix ans = power(adj, t);
    cout << ans[5 * s][5 * e] << '\n';

    return 0;
}