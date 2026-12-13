#include <bits/stdc++.h>
using namespace std;

typedef pair<int, int> pii;
const int MX = 1000;

int n, m;
bool board[MX + 5][MX + 5];
bool vis[MX + 5][MX + 5];
int dx[4] = { 0, 1, 0, -1 };
int dy[4] = { 1, 0, -1, 0 };

void bfs(int x, int y) {
    queue<pii> q;
    q.push({ x, y });
    vis[x][y] = true;

    while (!q.empty()) {
        auto [cx, cy] = q.front(); q.pop();
        for (int dir = 0; dir < 4; dir++) {
            int nx = (cx + dx[dir] + n) % n;
            int ny = (cy + dy[dir] + m) % m;
            if (vis[nx][ny] || board[nx][ny]) continue;
            q.push({ nx, ny });
            vis[nx][ny] = true;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> n >> m;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> board[i][j];

    int cnt = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (vis[i][j] || board[i][j]) continue;
            bfs(i, j);
            cnt++;
        }
    }

    cout << cnt << '\n';
    return 0;
}