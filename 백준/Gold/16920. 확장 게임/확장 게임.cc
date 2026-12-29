#include <bits/stdc++.h>
using namespace std;

using pii = pair<int, int>;
const int MX = 1000;

int n, m, p;
string board[MX + 5];
int dx[4] = { 0, 1, 0, -1 };
int dy[4] = { 1, 0, -1, 0 };
int maxMove[10];
int res[10];

void bfs() {
    queue<pii> q[10];
    int unoccupied = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (board[i][j] == '#') continue;
            if (board[i][j] == '.') unoccupied++;
            else {
                int idx = board[i][j] - '0';
                q[idx].push({ i, j });
                res[idx]++;
            }
        }
    }
    
    bool changed;
    do {
        changed = false;
        for (int idx = 1; idx <= p && unoccupied > 0; idx++) {
            for (int mv = 0; mv < maxMove[idx] && !q[idx].empty(); mv++) {
                queue<pii> nq;
                while (!q[idx].empty()) {
                    auto [cx, cy] = q[idx].front(); q[idx].pop();
                    for (int dir = 0; dir < 4; dir++) {
                        int nx = cx + dx[dir];
                        int ny = cy + dy[dir];
                        if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
                        if (board[nx][ny] != '.') continue;
                        board[nx][ny] = idx + '0';
                        nq.push({ nx, ny });
                        res[idx]++;
                        unoccupied--;
                        changed = true;
                    }
                }
                q[idx] = move(nq);
            }
        }
    } while (changed && unoccupied > 0);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> n >> m >> p;
    for (int idx = 1; idx <= p; idx++) cin >> maxMove[idx];
    for (int i = 0; i < n; i++) cin >> board[i];

    bfs();

    for (int idx = 1; idx <= p; idx++) cout << res[idx] << ' ';
    return 0;
}