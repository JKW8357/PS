#include <bits/stdc++.h>
using namespace std;

using pii = pair<int, int>;

pii shark;
vector<vector<vector<int>>> fishes(4, vector<vector<int>>(4));
vector<vector<int>> sharkDir(64, vector<int>(3, 0));
vector<vector<int>> smell(4, vector<int>(4, 0));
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
    vector<vector<vector<int>>> newFishes(4, vector<vector<int>>(4));

    for (int x = 0; x < 4; x++) {
        for (int y = 0; y < 4; y++) {
            for (int d : fishes[x][y]) {
                bool moved = false;

                for (int dir = 0; dir < 8; dir++) {
                    int nd = (d - dir + 8) % 8;
                    int nx = x + dx[nd];
                    int ny = y + dy[nd];

                    if (nx < 0 || nx >= 4 || ny < 0 || ny >= 4) continue;
                    if (shark == pii{ nx, ny }) continue;
                    if (smell[nx][ny] > 0) continue;

                    newFishes[nx][ny].push_back(nd);
                    moved = true;
                    break;
                }

                if (!moved) newFishes[x][y].push_back(d);
            }
        }
    }

    fishes = move(newFishes);
}

void moveShark() {
    auto& [sx, sy] = shark;
    int mxCnt = -1;

    pii newShark(shark);
    vector<vector<vector<int>>> newFishes(fishes);
    vector<vector<int>> newSmell(smell);

    for (int route = 0; route < 64; route++) {
        int cnt = 0;
        int nx = sx;
        int ny = sy;

        vector<vector<vector<int>>> tmpFishes(fishes);
        vector<vector<int>> tmpSmell(smell);

        bool impossible = false;
        for (int step = 0; step < 3; step++) {
            int dir = sharkDir[route][step];
            nx += dx[dir];
            ny += dy[dir];

            if (nx < 0 || nx >= 4 || ny < 0 || ny >= 4) {
                impossible = true;
                break;
            }

            if ((int)tmpFishes[nx][ny].size() > 0) {
                cnt += (int)tmpFishes[nx][ny].size();
                tmpFishes[nx][ny].clear();
                tmpSmell[nx][ny] = 3;
            }
        }

        if (impossible || mxCnt >= cnt) continue;
        mxCnt = max(mxCnt, cnt);
        newShark = { nx, ny };
        newFishes = move(tmpFishes);
        newSmell = move(tmpSmell);
    }

    shark = move(newShark);
    fishes = move(newFishes);
    smell = move(newSmell);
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
        fishes[fx][fy].push_back(d);
    }

    int sx, sy;
    cin >> sx >> sy;
    sx--; sy--;
    shark = { sx, sy };

    makeSharkDir();
    while (s--) {
        vector<vector<vector<int>>> duplicated(fishes);
        moveFishes();
        moveShark();
        fade();
        for (int x = 0; x < 4; x++)
            for (int y = 0; y < 4; y++)
                for (int d : duplicated[x][y])
                    fishes[x][y].push_back(d);
    }
    
    int ans = 0;
    for (int x = 0; x < 4; x++)
        for (int y = 0; y < 4; y++)
            ans += (int)fishes[x][y].size();

    cout << ans << '\n';
    return 0;
}