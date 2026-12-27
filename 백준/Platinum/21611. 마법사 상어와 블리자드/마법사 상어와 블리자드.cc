#include <bits/stdc++.h>
using namespace std;

using pii = pair<int, int>;
const int MX = 49;

int n, m, d, s;
int board[MX * MX + 5];
int coord[MX * MX + 5];
int dx[4] = { -1, 1, 0, 0 };
int dy[4] = { 0, 0, -1, 1 };
int res[4];

void indexing() {
    vector<int> dirOrder = { 2, 1, 3, 0 };
    int x = n / 2, y = n / 2, num = 0;
    int dir = 0, dirIdx = 0;

    for (int dis = 1; dis <= n - 1; dis++) {
        for (int cnt = 1; cnt <= 2; cnt++) {
            dir = dirOrder[dirIdx];
            dirIdx = (dirIdx + 1) % 4;

            for (int d = 1; d <= dis; d++) {
                x += dx[dir];
                y += dy[dir];
                coord[++num] = x * n + y;
            }
        }
    }

    dir = dirOrder[dirIdx];
    for (int d = 1; d <= n - 1; d++) {
        x += dx[dir];
        y += dy[dir];
        coord[++num] = x * n + y;
    }
}

int& marble(int num) {
    return board[coord[num]];
}

pii countGroups(int num) {
    int color = marble(num), cnt = 0;
    while (num + cnt <= n * n - 1 && marble(num + cnt) == color) cnt++;
    return { color, cnt };
}

void fillBlanks() {
    int blanks = 0;
    for (int num = 1; num <= n * n - 1; num++) {
        if (marble(num) == 0) blanks++;
        else if (blanks == 0) continue;
        else swap(marble(num), marble(num - blanks));
    }
}

void blizzard(int d, int s) {
    for (int dis = 1; dis <= s; dis++) {
        int x = n / 2 + dx[d] * dis;
        int y = n / 2 + dy[d] * dis;
        board[x * n + y] = 0;
    }

    fillBlanks();
}

void explode() {
    bool exploded;
    do {
        exploded = false;
        
        int num = 1;
        while (num <= n * n - 1 && marble(num) != 0) {
            auto [color, cnt] = countGroups(num);
            if (cnt >= 4) {
                res[color] += cnt;
                while (cnt--) marble(num++) = 0;
                exploded = true;
            }
            else num += cnt;
        }

        fillBlanks();
    } while (exploded);
}

void change() {
    vector<int> newMarbles = { 0 };

    int num = 1;
    while (num <= n * n - 1 && marble(num) != 0) {
        auto [color, cnt] = countGroups(num);
        newMarbles.push_back(cnt);
        newMarbles.push_back(color);
        for (int c = 0; c < cnt; c++) marble(num++) = 0;
    }

    for (int num = 1; num <= min(n * n - 1, (int)newMarbles.size() - 1); num++)
        marble(num) = newMarbles[num];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> n >> m;
    indexing();

    for (int x = 0; x < n; x++)
        for (int y = 0; y < n; y++)
            cin >> board[x * n + y];

    while (m--) {
        int d, s;
        cin >> d >> s;
        blizzard(--d, s);
        explode();
        change();
    }

    int ans = 0;
    for (int color = 1; color <= 3; color++)
        ans += color * res[color];
    cout << ans << '\n';

    return 0;
}