#include <bits/stdc++.h>
using namespace std;

const int MX = 1024;

int t, k, a, b;
string board[MX + 5];

bool check(int x, int y, int h) {
    for (int i = 0; i < h; i++)
        for (int j = 0; j < h; j++)
            if (board[x + i][y + j] != ' ') return false;
    return true;
}

void solve(int x, int y, int k) {
    int h = k / 2;
    char c;

    if (k == 2) c = ((x / 2 + y / 2) % 2 == 0) ? 'a' : 'b';
    else c = 'c';

    if (check(x, y, h)) board[x + h - 1][y + h - 1] = c;
    if (check(x + h, y, h)) board[x + h][y + h - 1] = c;
    if (check(x, y + h, h)) board[x + h - 1][y + h] = c;
    if (check(x + h, y + h, h)) board[x + h][y + h] = c;

    if (k == 2) return;

    solve(x, y, h);
    solve(x + h, y, h);
    solve(x, y + h, h);
    solve(x + h, y + h, h);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> t >> k;
    k = 1 << k;

    while (t--) {
        for (int i = 0; i < k; i++) board[i].assign(k, ' ');

        cin >> a >> b;
        a -= 1; b -= 1;
        board[a][b] = '@';

        solve(0, 0, k);

        for (int i = 0; i < k; i++) cout << board[i] << '\n';
    } 

    return 0;
}