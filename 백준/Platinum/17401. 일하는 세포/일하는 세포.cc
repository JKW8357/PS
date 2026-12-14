#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef vector<vector<ll>> matrix;
const ll MOD = (ll)(1e9 + 7);

vector<matrix> adj;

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

    ll t, n, d;
    cin >> t >> n >> d;

    adj.resize(t, matrix(n, vector<ll>(n, 0)));
    for (int i = 0; i < t; i++) {
        int m; cin >> m;
        while (m--) {
            int a, b, c;
            cin >> a >> b >> c;
            a--; b--;
            adj[i][a][b] = c;
        }
    }

    int q = d / t;
    int r = d % t;

    matrix m1(n, vector<ll>(n, 0));
    for (int i = 0; i < n; i++) m1[i][i] = 1;
    for (int i = 0; i < t; i++) m1 = m1 * adj[i];

    matrix m2(n, vector<ll>(n, 0));
    for (int i = 0; i < n; i++) m2[i][i] = 1;
    for (int i = 0; i < r; i++) m2 = m2 * adj[i];

    matrix ans = power(m1, q) * m2;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) cout << ans[i][j] << ' ';
        cout << '\n';
    }

    return 0;
}