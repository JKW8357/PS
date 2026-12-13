#include <bits/stdc++.h>
using namespace std;

typedef tuple<int, int, int, int> tp;
const int MX = 20;

int n;
int board[MX + 5][MX + 5];
int like[MX * MX + 5][4];
int dx[4] = { 1, 0, -1, 0 };
int dy[4] = { 0, 1, 0, -1 };

bool isPreferred(int num, int target) {
    for (int i = 0; i < 4; i++)
        if (like[num][i] == target) return true;
    return false;
}

void place(int num) {
    for (int i = 0; i < 4; i++) cin >> like[num][i];
    vector<tp> cand;

    for (int x = 0; x < n; x++) {
        for (int y = 0; y < n; y++) {
            if (board[x][y] != 0) continue;
            int preferred = 0, vacant = 0;
            for (int dir = 0; dir < 4; dir++) {
                int nx = x + dx[dir];
                int ny = y + dy[dir];
                if (nx < 0 || nx >= n || ny < 0 || ny >= n) continue;
                if (isPreferred(num, board[nx][ny])) preferred++;
                if (board[nx][ny] == 0) vacant++;
            }
            cand.push_back({ preferred, vacant, -x, -y });
        }
        sort(cand.begin(), cand.end(), greater<tp>());
    }

    auto [preferred, vacant, x, y] = cand[0];
    x = -x; y = -y;
    board[x][y] = num;
}

int getScore() {
    int res = 0;
    for (int x = 0; x < n; x++) {
        for (int y = 0; y < n; y++) {
            int p = 0;
            for (int dir = 0; dir < 4; dir++) {
                int nx = x + dx[dir];
                int ny = y + dy[dir];
                if (nx < 0 || nx >= n || ny < 0 || ny >= n) continue;
                if (isPreferred(board[x][y], board[nx][ny])) p++;
            }
            if (p != 0) res += (int)pow(10, p - 1);
        }
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> n;
    for (int i = 0; i < n * n; i++) {
        int num; cin >> num;
        place(num);
    }

    int score = getScore();
    cout << score << '\n';

    return 0;
}