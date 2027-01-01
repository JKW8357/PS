#include <bits/stdc++.h>
using namespace std;

using pii = pair<int, int>;
const int MX = 200;

int n;
vector<vector<int>> board;
vector<vector<bool>> vis;
const int dx[4] = { 0, 1, 0, -1 };
const int dy[4] = { 1, 0, -1, 0 };

bool check(int l, int h) {
    if (board[0][0] < l || board[0][0] > h) return false;
    vis.assign(n, vector<bool>(n, false));

    queue<pii> q;
    q.push({ 0, 0 });
    vis[0][0] = true;

    while (!q.empty()) {
        auto [cx, cy] = q.front(); q.pop();
        for (int dir = 0; dir < 4; dir++) {
            int nx = cx + dx[dir];
            int ny = cy + dy[dir];

            if (nx < 0 || nx >= n || ny < 0 || ny >= n) continue;
            if (vis[nx][ny] || board[nx][ny] < l || board[nx][ny] > h) continue;

            q.push({ nx, ny });
            vis[nx][ny] = true;
        }
    }

    return vis[n - 1][n - 1];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> n;
    board.assign(n, vector<int>(n, 0));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> board[i][j];

    int l = 0, r = 0;
    int ans = INT_MAX;

    while (l <= r && r <= MX) {
        if (check(l, r)) {
            ans = min(ans, r - l);
            if (ans == 0) break;
            l++;
        }
        else r++;
    }

    cout << ans << '\n';
    return 0;
}