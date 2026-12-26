#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<string> ans;
    vector<vector<int>> alphabet(n, vector<int>(26, 0));
    vector<vector<int>> pos(m + 1);

    for (int i = 0; i < n; i++) {
        int l; cin >> l;
        ans.push_back(string(l, ' '));
    }

    for (int i = 0; i < n; i++)
        for (int j = 0; j < 26; j++)
            cin >> alphabet[i][j];

    for (int x = 1; x <= m; x++) {
        int k; cin >> k;
        while (k--) {
            int p; cin >> p;
            pos[x].push_back(--p);
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < 26; j++) {
            int x = alphabet[i][j];
            for (int p : pos[x]) ans[i][p] = j + 'A';
        }
    }

    for (auto& a : ans) cout << a << '\n';
    return 0;
}