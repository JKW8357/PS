#include <bits/stdc++.h>
using namespace std;

typedef tuple<int, int, int> tp;
const int MX = 1000;

int n, m, k;
int board[MX + 5][MX + 5];
bool vis[MX + 5][MX + 5];
int dx[4] = { 1, 0, -1, 0 };
int dy[4] = { 0, 1, 0, -1 };

void bfs(int k) {
    priority_queue<tp> pq;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (i == 1 || i == n || j == 1 || j == m) {
                pq.push({ board[i][j], i, j });
                vis[i][j] = true;
            }   
        }
    }

    while (!pq.empty()) {
        auto [num, cx, cy] = pq.top(); pq.pop();
        cout << cx << ' ' << cy << '\n';
        if (--k == 0) return;

        for (int dir = 0; dir < 4; dir++) {
            int nx = cx + dx[dir];
            int ny = cy + dy[dir];
            if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
            if (vis[nx][ny]) continue;
            pq.push({ board[nx][ny], nx, ny });
            vis[nx][ny] = true;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> n >> m;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            cin >> board[i][j];

    cin >> k;
    bfs(k);

    return 0;
}