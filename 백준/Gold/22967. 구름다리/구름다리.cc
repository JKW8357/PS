#include <bits/stdc++.h>
using namespace std;

const int MX = 300;
bool adj[MX + 5][MX + 5];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n; cin >> n;
    for (int i = 1; i <= n - 1; i++) {
        int u, v;
        cin >> u >> v;
        adj[u][v] = adj[v][u] = true;
    }

    if (n <= 4) {
        int k = (n - 2) * (n - 1) / 2, r = 1;
        cout << k << '\n' << r << '\n';
        for (int i = 1; i <= n; i++)
            for (int j = i + 1; j <= n; j++)
                if (!adj[i][j]) cout << i << ' ' << j << '\n';
    }

    else {
        int k = 0, r = 2;
        for (int i = 2; i <= n; i++)
            if (!adj[1][i]) k++;
        cout << k << '\n' << r << '\n';
        for (int i = 2; i <= n; i++)
            if (!adj[1][i])
                cout << 1 << ' ' << i << '\n';
    }

    return 0;
}