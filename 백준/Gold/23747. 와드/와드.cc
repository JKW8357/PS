#include <bits/stdc++.h>
using namespace std;

typedef pair<int, int> pii;
const int MX = 1000;

int r, c;
string command;
string board[MX + 5];
bool vis[MX + 5][MX + 5];
int dx[4] = { -1, 1, 0, 0 };
int dy[4] = { 0, 0, -1, 1 };
map<char, int> mapping = {
    {'U', 0 },
    {'D', 1 },
    {'L', 2,},
    {'R', 3 }
};

void ward(int x, int y) {
    queue<pii> q;
    q.push({ x, y });
    vis[x][y] = true;

    while (!q.empty()) {
        auto [cx, cy] = q.front(); q.pop();
        for (int dir = 0; dir < 4; dir++) {
            int nx = cx + dx[dir];
            int ny = cy + dy[dir];
            if (nx < 0 || nx >= r || ny < 0 || ny >= c) continue;
            if (vis[nx][ny] || board[nx][ny] != board[cx][cy]) continue;
            q.push({ nx, ny });
            vis[nx][ny] = true;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> r >> c;
    for (int i = 0; i < r; i++) cin >> board[i];

    int x, y;
    cin >> x >> y >> command;
    x--; y--;
    pii h = { x, y };

    auto& [cx, cy] = h;
    for (int i = 0; i < (int)command.size(); i++) {
        char c = command[i];
        if (c == 'W') ward(cx, cy);
        else {
            int dir = mapping[c];
            cx += dx[dir];
            cy += dy[dir];
        }
    }

    vis[cx][cy] = true;
    for (int dir = 0; dir < 4; dir++) {
        int nx = cx + dx[dir];
        int ny = cy + dy[dir];
        if (nx < 0 || nx >= r || ny < 0 || ny >= c) continue;
        vis[nx][ny] = true;
    }

    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++)
            cout << (vis[i][j] ? '.' : '#');
        cout << '\n';
    }

    return 0;
}