#include <bits/stdc++.h>
using namespace std;

typedef pair<int, int> pii;
const int MX = 20;

int n, m, k;
int board[MX + 5][MX + 5];
bool vis[MX + 5][MX + 5];
vector<int> dice = { 1, 2, 3, 4, 5, 6 };
int dx[4] = { 0, 1, 0, -1 };
int dy[4] = { 1, 0, -1, 0 };

map<int, vector<int>> mapping = {
    {0, { 3, 1, 0, 5, 4, 2 }},
    {1, { 1, 5, 2, 3, 0, 4 }},
    {2, { 2, 1, 5, 0, 4, 3 }},
    {3, { 4, 0, 2, 3, 5, 1 }},
};

int bfs(int sx, int sy) {
    queue<pii> q;
    q.push({ sx, sy });
    vis[sx][sy] = true;
    int b = board[sx][sy], c = 1;

    while (!q.empty()) {
        auto [cx, cy] = q.front(); q.pop();
        for (int dir = 0; dir < 4; dir++) {
            int nx = cx + dx[dir];
            int ny = cy + dy[dir];
            if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
            if (vis[nx][ny] || board[nx][ny] != b) continue;
            q.push({ nx, ny });
            vis[nx][ny] = true;
            c++;
        }
    }

    int res = b * c;
    return res;
}

void roll(int& cx, int& cy, int& dir, int& score) {
    int nx = cx + dx[dir];
    int ny = cy + dy[dir];
    if (nx < 0 || nx >= n || ny < 0 || ny >= m) {
        dir = (dir + 2) % 4;
        nx = cx + dx[dir];
        ny = cy + dy[dir];
    }

    vector<int> tmp(dice);
    for (int i = 0; i < 6; i++) tmp[i] = dice[mapping[dir][i]];
    dice = move(tmp);
    cx = nx; cy = ny;

    for (int i = 0; i < n; i++) fill(vis[i], vis[i] + m, false);
    score += bfs(cx, cy);

    int a = dice[5], b = board[cx][cy];
    if (a > b) dir = (dir + 1) % 4;
    if (a < b) dir = (dir + 3) % 4;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> n >> m >> k;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> board[i][j];

    int x = 0, y = 0, dir = 0, score = 0;
    while (k--) { roll(x, y, dir, score); }
    cout << score << '\n';

    return 0;
}