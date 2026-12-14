#include <bits/stdc++.h>
using namespace std;

typedef pair<int, int> pii;
const int MX = 50;

int n, l, r;
int board[MX + 5][MX + 5];
bool vis[MX + 5][MX + 5];
int dx[4] = { 0, 1, 0, -1 };
int dy[4] = { 1, 0, -1, 0 };

bool bfs(int sx, int sy) {
    queue<pii> q;
    q.push({ sx, sy });
    vis[sx][sy] = true;

    int sum = 0, cnt = 0;
    vector<pii> group;

    while (!q.empty()) {
        auto [cx, cy] = q.front(); q.pop();
        sum += board[cx][cy]; cnt++;
        group.push_back({ cx, cy });

        for (int dir = 0; dir < 4; dir++) {
            int nx = cx + dx[dir];
            int ny = cy + dy[dir];
            if (nx < 0 || nx >= n || ny < 0 || ny >= n || vis[nx][ny]) continue;

            int diff = abs(board[nx][ny] - board[cx][cy]);
            if (diff < l || diff > r) continue;

            q.push({ nx, ny });
            vis[nx][ny] = true;
        }
    }

    int avg = sum / cnt;
    for (const auto& [x, y] : group) board[x][y] = avg;

    return cnt > 1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> n >> l >> r;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> board[i][j];

    int days = 0;
    bool check = false;

    do {
        check = false;
        for (int i = 0; i < n; i++)
            fill(vis[i], vis[i] + n, false);

        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (!vis[i][j] && bfs(i, j)) check = true;

        if (check) days++;
    } while (check);

    cout << days << '\n';
    return 0;
}