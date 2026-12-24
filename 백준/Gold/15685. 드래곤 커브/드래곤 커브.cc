#include <bits/stdc++.h>
using namespace std;

const int MX = 100;
bool board[MX + 5][MX + 5];
int dx[4] = { 0, -1, 0, 1 };
int dy[4] = { 1, 0, -1, 0 };
vector<int> dirs;

void makeDirs(int d, int g) {
    if (g == 0) {
        dirs.push_back(d);
        return;
    }
    makeDirs(d, g - 1);
    for (int i = (int)dirs.size() - 1; i >= 0; i--)
        dirs.push_back((dirs[i] + 1) % 4);
}

void draw(int x, int y) {
    board[x][y] = true;
    for (int dir : dirs) {
        x += dx[dir];
        y += dy[dir];
        board[x][y] = true;
    }
}

int countSquares() {
    int res = 0;
    for (int i = 0; i < MX; i++)
        for (int j = 0; j < MX; j++)
            if (board[i][j] && board[i + 1][j] && 
                board[i][j + 1] && board[i + 1][j + 1]) res++;
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n; cin >> n;
    while (n--) {
        int x, y, d, g;
        cin >> x >> y >> d >> g;
        dirs.clear();
        makeDirs(d, g);
        swap(x, y);
        draw(x, y);
    }

    int ans = countSquares();
    cout << ans << '\n';

    return 0;
}