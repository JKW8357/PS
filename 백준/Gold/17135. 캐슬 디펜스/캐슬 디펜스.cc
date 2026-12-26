#include <bits/stdc++.h>
using namespace std;

using pii = pair<int, int>;

int n, m, d;
vector<vector<int>> board, simul, dis;
vector<bool> mask;
int archors[3];
int dx[3] = { 0, -1, 0 };
int dy[3] = { -1, 0, 1 };

void selectTarget(int x, int y, set<pii>& targetList) {
    dis.assign(n + 1, vector<int>(m, -1));

    queue<pii> q;
    q.push({ x, y });
    dis[x][y] = 0;

    while (!q.empty()) {
        auto [cx, cy] = q.front(); q.pop();
        if (simul[cx][cy]) {
            targetList.insert({ cx, cy });
            return;
        }

        for (int dir = 0; dir < 3; dir++) {
            int nx = cx + dx[dir];
            int ny = cy + dy[dir];
            int nd = dis[cx][cy] + 1;

            if (nx < 0 || ny < 0 || ny >= m) continue;
            if (dis[nx][ny] != -1 || nd > d) continue;

            q.push({ nx, ny });
            dis[nx][ny] = nd;
        }
    }
}

void attack(int& curTargets, int& killCnt) {
    set<pii> targetList;
    for (int idx = 0; idx < 3; idx++)
        selectTarget(n, archors[idx], targetList);

    for (auto [x, y] : targetList) {
        simul[x][y] = 0;
        curTargets--;
        killCnt++;
    }
}

void moveTargets(int& curTargets) {
    for (int j = 0; j < m; j++)
        if (simul[n - 1][j]) curTargets--;

    for (int i = n - 1; i > 0; i--)
        simul[i] = simul[i - 1];

    simul[0].assign(m, 0);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> n >> m >> d;
    board.resize(n + 1, vector<int>(m, 0));

    int targets = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> board[i][j];
            if (board[i][j]) targets++;
        }
    }

    mask.resize(m, false);
    mask[m - 3] = mask[m - 2] = mask[m - 1] = true;

    int mxKillCnt = 0;
    do {
        simul = board;
        int curTargets = targets;
        int killCnt = 0;

        for (int j = 0, idx = 0; j < m; j++)
            if (mask[j]) archors[idx++] = j;

        while (curTargets > 0) {
            attack(curTargets, killCnt);
            moveTargets(curTargets);
        }

        mxKillCnt = max(mxKillCnt, killCnt);
    } while (next_permutation(mask.begin(), mask.end()));

    cout << mxKillCnt << '\n';
    return 0;
}