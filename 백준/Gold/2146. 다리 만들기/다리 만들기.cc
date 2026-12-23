#include <bits/stdc++.h>
using namespace std;

using pii = pair<int, int>;
const int MX = 100;

int n;
int board[MX + 5][MX + 5];
int bridges[MX + 5][MX + 5];
bool vis[MX + 5][MX + 5];
int dis[MX + 5][MX + 5];
int dx[4] = { 0, 1, 0, -1 };
int dy[4] = { 1, 0, -1, 0 };

void floodFill(int x, int y, int idx) {
    queue<pii> q;
    q.push({ x, y });
    vis[x][y] = true;

    while (!q.empty()) {
        auto [cx, cy] = q.front(); q.pop();
        board[cx][cy] = idx;

        for (int dir = 0; dir < 4; dir++) {
            int nx = cx + dx[dir];
            int ny = cy + dy[dir];
            if (nx < 0 || nx >= n || ny < 0 || ny >= n) continue;
            if (vis[nx][ny] || board[nx][ny] == 0) continue; 
            q.push({ nx, ny });
            vis[nx][ny] = true;
        }
    }
}

int solve() {
    for (int i = 0; i < n; i++)
        fill(dis[i], dis[i] + n, -1);

    queue<pii> q;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (board[i][j] == 0) continue;
            q.push({ i, j });
            dis[i][j] = 0;
            bridges[i][j] = board[i][j];
        }
    }

    int ans = INT_MAX;
    while (!q.empty()) {
        auto [cx, cy] = q.front(); q.pop();
        for (int dir = 0; dir < 4; dir++) {
            int nx = cx + dx[dir];
            int ny = cy + dy[dir];
            if (nx < 0 || nx >= n || ny < 0 || ny >= n) continue;
            if (board[nx][ny] != 0) continue;

            if (bridges[nx][ny] != 0) {
                if (bridges[nx][ny] == bridges[cx][cy]) continue;
                ans = min(ans, dis[nx][ny] + dis[cx][cy]);
                continue;
            }

            q.push({ nx, ny });
            dis[nx][ny] = dis[cx][cy] + 1;
            bridges[nx][ny] = bridges[cx][cy];
        }
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> n;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> board[i][j];

    int idx = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (board[i][j] == 1 && !vis[i][j])
                floodFill(i, j, ++idx);

    int ans = solve();
    cout << ans << '\n';

    return 0;
}