#include <bits/stdc++.h>
using namespace std;

const int MX = 100;
string board[MX + 5];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; i++) cin >> board[i];

    int ans = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (board[i][j] == '.') continue;
            if (i > 0 && board[i - 1][j] != '.' && board[i][j] != board[i - 1][j]) ans++;
            if (j > 0 && board[i][j - 1] != '.' && board[i][j] != board[i][j - 1]) ans++;
        }
    }

    cout << ans << '\n';
    return 0;
}