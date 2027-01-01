#include <bits/stdc++.h>
using namespace std;

using pii = pair<int, int>;

int h, w;
vector<string> board;
vector<vector<bool>> vis;
const int dx[4] = { 0, 1, 0, -1 };
const int dy[4] = { 1, 0, -1, 0 };
vector<vector<pii>> doors;
vector<bool> keys;

int bfs() {
    queue<pii> q;
    q.push({ 0, 0 });
    vis[0][0] = true;

    int res = 0;
    while (!q.empty()) {
        auto [cx, cy] = q.front(); q.pop();
        for (int dir = 0; dir < 4; dir++) {
            int nx = cx + dx[dir];
            int ny = cy + dy[dir];

            if (nx < 0 || nx >= h + 2 || ny < 0 || ny >= w + 2) continue;
            if (vis[nx][ny] || board[nx][ny] == '*') continue;

            if (board[nx][ny] == '$') {
                board[nx][ny] = '.';
                res++;
            }

            if (board[nx][ny] >= 'A' && board[nx][ny] <= 'Z') {
                int key = board[nx][ny] - 'A';
                doors[key].push_back({ nx, ny });
                if (keys[key]) {
                    for (auto& [x, y] : doors[key]) board[x][y] = '.';
                    doors[key].clear();
                }
                else continue;
            }

            if (board[nx][ny] >= 'a' && board[nx][ny] <= 'z') {
                int key = board[nx][ny] - 'a';
                keys[key] = true;
                board[nx][ny] = '.';
                for (auto& [x, y] : doors[key]) {
                    q.push({ x, y });
                    vis[x][y] = true;
                }
            }

            q.push({ nx, ny });
            vis[nx][ny] = true;
        }
    }

    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int t; cin >> t;
    while (t--) {
        cin >> h >> w;

        board.assign(h + 2, string(w + 2, '.'));
        vis.assign(h + 2, vector<bool>(w + 2, false));
        doors.assign(26, vector<pii>());
        keys.assign(26, false);

        for (int i = 1; i <= h; i++)
            for (int j = 1; j <= w; j++)
                cin >> board[i][j];

        string k; cin >> k;
        if (k != "0") for (char& c : k) keys[c - 'a'] = true;

        int ans = bfs();
        cout << ans << '\n';
    }

    return 0;
}