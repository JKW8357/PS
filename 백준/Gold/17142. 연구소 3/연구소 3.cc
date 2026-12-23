#include <bits/stdc++.h>
using namespace std;

using pii = pair<int, int>;
const int MX = 50;

int n, m;
int board[MX + 5][MX + 5];
int dis[MX + 5][MX + 5];
int dx[4] = { 0, 1, 0, -1 };
int dy[4] = { 1, 0, -1, 0 };
vector<pii> coord;
vector<bool> mask;

int bfs(int cnt) {
    queue<pii> q;
    for (int i = 0; i < (int)mask.size(); i++) {
        if (mask[i]) continue;
        auto& [x, y] = coord[i];
        q.push({ x, y });
        dis[x][y] = 0;
    }

    int mx = 0;
    while (!q.empty()) {
        auto [cx, cy] = q.front(); q.pop();
        if (board[cx][cy] == 0) {
            mx = max(mx, dis[cx][cy]);
            cnt--;
        }

        for (int dir = 0; dir < 4; dir++) {
            int nx = cx + dx[dir];
            int ny = cy + dy[dir];
            if (nx < 0 || nx >= n || ny < 0 || ny >= n) continue;
            if (dis[nx][ny] != -1 || board[nx][ny] == 1) continue;
            q.push({ nx, ny });
            dis[nx][ny] = dis[cx][cy] + 1;
        }
    }

    return cnt == 0 ? mx : INT_MAX;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> n >> m;
    int cnt = n * n;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> board[i][j];
            if (board[i][j] != 0) cnt--;
            if (board[i][j] == 2) coord.push_back({ i, j });
        }
    }

    int ans = INT_MAX;
    mask.assign(coord.size(), true);
    fill(mask.begin(), mask.begin() + m, false);

    do {
        for (int i = 0; i < n; i++)
            fill(dis[i], dis[i] + n, -1);
        ans = min(ans, bfs(cnt));
    } while (next_permutation(mask.begin(), mask.end()));

    cout << (ans != INT_MAX ? ans : -1) << '\n';
    return 0;
}