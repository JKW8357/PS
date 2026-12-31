#include <bits/stdc++.h>
using namespace std;

using pii = pair<int, int>;
using tup = tuple<int, int, int, int>;

int n, m;
vector<vector<int>> board;
vector<vector<bool>> vis;
vector<pii> coords;
int dx[4] = { 0, 1, 0, -1 };
int dy[4] = { 1, 0, -1, 0 };

tup findGroup(int sx, int sy) {
    coords.clear();

    queue<pii> q;
    q.push({ sx, sy });
    vis[sx][sy] = true;

    int cnt = 0, rainbowCnt = 0;
    while (!q.empty()) {
        auto [cx, cy] = q.front(); q.pop();
        coords.push_back({ cx, cy });
        if (board[cx][cy] == 0) rainbowCnt++;
        cnt++;

        for (int dir = 0; dir < 4; dir++) {
            int nx = cx + dx[dir];
            int ny = cy + dy[dir];

            if (nx < 0 || nx >= n || ny < 0 || ny >= n) continue;
            if (vis[nx][ny] || board[nx][ny] < 0) continue;

            if (board[nx][ny] == 0 || board[nx][ny] == board[sx][sy]) {
                q.push({ nx, ny });
                vis[nx][ny] = true;
            }
        }
    }

    return { cnt, rainbowCnt, sx, sy };
}

int removeLargestGroup() {
    vis.assign(n, vector<bool>(n, false));

    vector<pii> rainbows;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (board[i][j] == 0) rainbows.push_back({ i, j });

    tup largestGroup = { 2, -1, -1, -1 };
    vector<pii> largestGroupCoords;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (vis[i][j] || board[i][j] <= 0) continue;
            for (auto& [rx, ry] : rainbows) vis[rx][ry] = false;
            auto group = findGroup(i, j);

            if (largestGroup < group) {
                largestGroup = group;
                largestGroupCoords.swap(coords);
            }
        }
    }

    int cnt = 0;
    for (auto& [x, y] : largestGroupCoords) {
        board[x][y] = -2;
        cnt++;
    }

    return cnt * cnt;
}

void drop() {
    for (int j = 0; j < n; j++) {
        int blanks = 0;
        for (int i = n - 1; i >= 0; i--) {
            if (board[i][j] == -2) blanks++;
            else if (board[i][j] == -1) blanks = 0;
            else if (blanks == 0) continue;
            else swap(board[i][j], board[i + blanks][j]);
        }
    }
}

void counterClockwise() {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < i; j++)
            swap(board[i][j], board[j][i]);

    for (int i = 0; i < n / 2; i++)
        for (int j = 0; j < n; j++)
            swap(board[i][j], board[n - 1 - i][j]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> n >> m;
    board.assign(n, vector<int>(n, 0));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> board[i][j];

    int total = 0;
    while (true) {
        int score = removeLargestGroup();
        if (score == 0) break;
        total += score;
        drop();
        counterClockwise();
        drop();
    }

    cout << total << '\n';
    return 0;
}