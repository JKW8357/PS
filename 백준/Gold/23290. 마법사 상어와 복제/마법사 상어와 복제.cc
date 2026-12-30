#include <bits/stdc++.h>
using namespace std;

using pii = pair<int, int>;

pii shark;
int fishes[4][4][8];
int sharkDir[64][3];
int smell[4][4];
int dx[8] = { 0, -1, -1, -1, 0, 1, 1, 1 };
int dy[8] = { -1, -1, 0, 1, 1, 1, 0, -1 };

void makeSharkDir() {
    const int mapping[4] = { 2, 0, 6, 4 };
    for (int route = 0; route < 64; route++) {
        int tmp = route;
        for (int d = 2; d >= 0; d--) {
            sharkDir[route][d] = mapping[tmp % 4];
            tmp /= 4;
        }
    }
}

void moveFishes() {
    int nxt[4][4][8] = {};

    for (int x = 0; x < 4; x++) {
        for (int y = 0; y < 4; y++) {
            for (int d = 0; d < 8; d++) {
                int cnt = fishes[x][y][d];
                if (cnt == 0) continue;
                bool moved = false;

                for (int i = 0; i < 8; i++) {
                    int nd = (d - i + 8) % 8;
                    int nx = x + dx[nd];
                    int ny = y + dy[nd];

                    if (nx < 0 || nx >= 4 || ny < 0 || ny >= 4) continue;
                    if (shark == pii{ nx, ny }) continue;
                    if (smell[nx][ny] > 0) continue;

                    nxt[nx][ny][nd] += cnt;
                    moved = true;
                    break;
                }

                if (!moved) nxt[x][y][d] += cnt;
            }
        }
    }

    for (int x = 0; x < 4; x++)
        for (int y = 0; y < 4; y++)
            for (int d = 0; d < 8; d++)
                fishes[x][y][d] = nxt[x][y][d];
}

void moveShark() {
    int mxCnt = -1;
    int bestRoute = -1;

    for (int route = 0; route < 64; route++) {
        auto [nx, ny] = shark;
        bool vis[4][4] = {};
        int totalCnt = 0;
        bool impossible = false;

        for (int step = 0; step < 3; step++) {
            int nd = sharkDir[route][step];
            nx += dx[nd];
            ny += dy[nd];

            if (nx < 0 || nx >= 4 || ny < 0 || ny >= 4) {
                impossible = true;
                break;
            }

            if (!vis[nx][ny]) {
                int cnt = accumulate(fishes[nx][ny], fishes[nx][ny] + 8, 0);
                totalCnt += cnt;
                vis[nx][ny] = true;
            }
        }

        if (impossible || mxCnt >= totalCnt) continue;
        mxCnt = max(mxCnt, totalCnt);
        bestRoute = route;
    }

    auto& [sx, sy] = shark;
    for (int step = 0; step < 3; step++) {
        int nd = sharkDir[bestRoute][step];
        sx += dx[nd];
        sy += dy[nd];

        for (int d = 0; d < 8; d++) {
            if (fishes[sx][sy][d] == 0) continue;
            fishes[sx][sy][d] = 0;
            smell[sx][sy] = 3;
        }
    }
}

void fade() {
    for (int x = 0; x < 4; x++)
        for (int y = 0; y < 4; y++)
            if (smell[x][y] > 0) smell[x][y]--;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int m, s;
    cin >> m >> s;

    while (m--) {
        int fx, fy, d;
        cin >> fx >> fy >> d;
        fx--; fy--; d--;
        fishes[fx][fy][d]++;
    }

    int sx, sy;
    cin >> sx >> sy;
    sx--; sy--;
    shark = { sx, sy };

    makeSharkDir();
    while (s--) {
        int duplicated[4][4][8];
        for (int x = 0; x < 4; x++)
            for (int y = 0; y < 4; y++)
                for (int d = 0; d < 8; d++)
                    duplicated[x][y][d] = fishes[x][y][d];

        moveFishes();
        moveShark();
        fade();

        for (int x = 0; x < 4; x++)
            for (int y = 0; y < 4; y++)
                for (int d = 0; d < 8; d++)
                    fishes[x][y][d] += duplicated[x][y][d];
    }
    
    int ans = 0;
    for (int x = 0; x < 4; x++)
        for (int y = 0; y < 4; y++)
            for (int d = 0; d < 8; d++)
                ans += fishes[x][y][d];

    cout << ans << '\n';
    return 0;
}