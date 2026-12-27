#include <bits/stdc++.h>
using namespace std;

using pii = pair<int, int>;
const int MX = 64;

int n, q;
int board[MX + 5][MX + 5];
int adj[MX + 5][MX + 5];
bool vis[MX + 5][MX + 5];
int dx[4] = { 0, 1, 0, -1 };
int dy[4] = { 1, 0, -1, 0 };
vector<int> level;

void clockwise(int sx, int sy, int l) {
    int len = 1 << l;

    for (int x = 0; x < len; x++)
        for (int y = 0; y < x; y++)
            swap(board[x + sx][y + sy], board[y + sx][x + sy]);

    for (int x = 0; x < len; x++)
        for (int y = 0; y < len / 2; y++)
            swap(board[x + sx][y + sy], board[x + sx][len - 1 - y + sy]);
}

void rotateBoards(int x, int y, int cl, int ml) {
    if (cl == ml) {
        clockwise(x, y, cl);
        return;
    }

    int len = 1 << (cl - 1);
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++)
            rotateBoards(x + i * len, y + j * len, cl - 1, ml);
}

void melt() {
    int len = (1 << n);

    for (int x = 0; x < len; x++) {
        for (int y = 0; y < len; y++) {
            adj[x][y] = 0;
            for (int dir = 0; dir < 4; dir++) {
                int nx = x + dx[dir];
                int ny = y + dy[dir];
                if (nx < 0 || nx >= len || ny < 0 || ny >= len) continue;
                if (board[nx][ny] != 0) adj[x][y]++;
            }
        }
    }

    for (int x = 0; x < len; x++)
        for (int y = 0; y < len; y++)
            if (adj[x][y] < 3 && board[x][y] != 0) board[x][y]--;
}

int bfs(int x, int y) {
    int len = (1 << n);
    int res = 0;

    queue<pii> q;
    q.push({ x, y });
    vis[x][y] = true;

    while (!q.empty()) {
        auto [cx, cy] = q.front(); q.pop();
        res++;

        for (int dir = 0; dir < 4; dir++) {
            int nx = cx + dx[dir];
            int ny = cy + dy[dir];
            if (nx < 0 || nx >= len || ny < 0 || ny >= len) continue;
            if (vis[nx][ny] || board[nx][ny] == 0) continue;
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

    cin >> n >> q;
    int len = (1 << n);

    for (int x = 0; x < len; x++)
        for (int y = 0; y < len; y++)
            cin >> board[x][y];

    while (q--) {
        int l; cin >> l;
        level.push_back(l);
    }

    for (int l : level) {
        rotateBoards(0, 0, n, l);
        melt();
    }
    
    int sum = 0, largest = 0;
    for (int x = 0; x < len; x++) {
        for (int y = 0; y < len; y++) {
            if (board[x][y] == 0) continue;
            sum += board[x][y];
            if (!vis[x][y]) largest = max(largest, bfs(x, y));
        }
    }

    cout << sum << '\n' << largest << '\n';
    return 0;
}