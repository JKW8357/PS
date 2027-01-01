#include <bits/stdc++.h>
using namespace std;

using tup =  tuple<int, int, int>;

int n, m;
vector<string> board;
vector<vector<vector<int>>> dis;
const int dx[4] = { 0, 1, 0, -1 };
const int dy[4] = { 1, 0, -1, 0 };

int bfs(int sx, int sy) {
    dis.assign(n, vector<vector<int>>(m, vector<int>(1 << 6, -1)));

    queue<tup> q;
    q.push({ sx, sy, 0 });
    dis[sx][sy][0] = 0;

    while (!q.empty()) {
        auto [cx, cy, keys] = q.front(); q.pop();
        if (board[cx][cy] == '1') return dis[cx][cy][keys];

        for (int dir = 0; dir < 4; dir++) {
            int nx = cx + dx[dir];
            int ny = cy + dy[dir];
            if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;

            int nkeys = keys;
            char nxt = board[nx][ny];

            if (dis[nx][ny][nkeys] != -1 || nxt == '#') continue;
            if (nxt >= 'A' && nxt <= 'F' && !(nkeys & (1 << (nxt - 'A')))) continue;
            if (nxt >= 'a' && nxt <= 'f') nkeys |= (1 << (nxt - 'a'));

            q.push({ nx, ny, nkeys });
            dis[nx][ny][nkeys] = dis[cx][cy][keys] + 1;
        }
    }

    return -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> n >> m;
    board.assign(n, string());
    for (int i = 0; i < n; i++) cin >> board[i];
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (board[i][j] != '0') continue;
            cout << bfs(i, j) << '\n';
            return 0;
        }
    }

    return 0;
}