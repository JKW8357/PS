#include <bits/stdc++.h>
using namespace std;

const int MX = 20;

int n, m, x, y, k;
int board[MX + 5][MX + 5];
vector<int> dice(6, 0);
int dx[4] = { 0, 0, -1, 1 };
int dy[4] = { 1, -1, 0, 0 };

map<int, vector<int>> mapping = {
    {0, { 3, 1, 0, 5, 4, 2 }},
    {1, { 2, 1, 5, 0, 4, 3 }},
    {2, { 1, 5, 2, 3, 0, 4 }},
    {3, { 4, 0, 2, 3, 5, 1 }},
};

bool roll(int& cx, int& cy, int dir) {
    int nx = cx + dx[dir];
    int ny = cy + dy[dir];
    if (nx < 0 || nx >= n || ny < 0 || ny >= m) return false;

    vector<int> tmp(6, 0);
    for (int i = 0; i < 6; i++) tmp[i] = dice[mapping[dir][i]];
    dice = move(tmp);

    if (board[nx][ny] == 0) board[nx][ny] = dice[5];
    else {
        dice[5] = board[nx][ny];
        board[nx][ny] = 0;
    }

    cx = nx; cy = ny;
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> n >> m >> x >> y >> k;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> board[i][j];

    while (k--) {
        int dir; cin >> dir; dir--;
        if (roll(x, y, dir)) cout << dice[0] << '\n';
    }

    return 0;
}