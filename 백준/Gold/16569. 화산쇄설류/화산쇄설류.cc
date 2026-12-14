#include <bits/stdc++.h>
using namespace std;

typedef pair<int, int> pii;
const int MX = 100;

int m, n, v, jx, jy;
int board[MX + 5][MX + 5];
bool volcano[MX + 5][MX + 5];
int flow[MX + 5][MX + 5];
int player[MX + 5][MX + 5];
int dx[4] = { 0, 1, 0, -1 };
int dy[4] = { 1, 0, -1, 0 };

void erupt(int sx, int sy, int st) {
    queue<pii> q;
    q.push({ sx, sy });
    flow[sx][sy] = st;

    while (!q.empty()) {
        auto [cx, cy] = q.front(); q.pop();
        for (int dir = 0; dir < 4; dir++) {
            int nx = cx + dx[dir];
            int ny = cy + dy[dir];
            int nt = flow[cx][cy] + 1;
            if (nx < 0 || nx >= m || ny < 0 || ny >= n) continue;
            if (flow[nx][ny] != -1 && flow[nx][ny] <= nt) continue;
            q.push({ nx, ny });
            flow[nx][ny] = nt;
        }
    }
}

pii escape(int sx, int sy) {
    queue<pii> q;
    q.push({ sx, sy });
    player[sx][sy] = 0;

    while (!q.empty()) {
        auto [cx, cy] = q.front(); q.pop();
        for (int dir = 0; dir < 4; dir++) {
            int nx = cx + dx[dir];
            int ny = cy + dy[dir];
            int nt = player[cx][cy] + 1;
            if (nx < 0 || nx >= m || ny < 0 || ny >= n) continue;
            if (player[nx][ny] != -1 || volcano[nx][ny]) continue;
            if (flow[nx][ny] <= nt) continue;
            q.push({ nx, ny });
            player[nx][ny] = nt;
        }
    }

    int mh = INT_MIN, mt = INT_MAX;
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (player[i][j] == -1) continue;
            if (mh < board[i][j]) {
                mh = board[i][j];
                mt = player[i][j];
            }
            if (mh == board[i][j])
                mt = min(mt, player[i][j]);
        }
    }

    return { mh, mt };
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> m >> n >> v >> jx >> jy;

    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            cin >> board[i][j];

    for (int i = 0; i < m; i++) {
        fill(flow[i], flow[i] + n, -1);
        fill(player[i], player[i] + n, -1);
    }

    while (v--) {
        int x, y, t;
        cin >> x >> y >> t;
        volcano[--x][--y] = true;
        erupt(x, y, t);
    }

    auto [mh, mt] = escape(--jx, --jy);
    cout << mh << ' ' << mt << '\n';

    return 0;
}