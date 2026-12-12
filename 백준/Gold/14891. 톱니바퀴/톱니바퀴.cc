#include <bits/stdc++.h>
using namespace std;

string gears[5];
bool vis[5];

void spin(int num, int dir) {
    string tmp = gears[num];
    for (int i = 0; i < 8; i++) tmp[i] = gears[num][(i - dir + 8) % 8];
    gears[num] = tmp;
}

void spread(int cur, int dir) {
    if (cur < 1 || cur > 4 || vis[cur]) return;
    vis[cur] = true;

    if (cur > 1 && gears[cur][6] != gears[cur - 1][2]) spread(cur - 1, -dir);
    if (cur < 4 && gears[cur][2] != gears[cur + 1][6]) spread(cur + 1, -dir);
    spin(cur, dir);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    for (int i = 1; i <= 4; i++) cin >> gears[i];

    int k; cin >> k;
    while (k--) {
        int num, dir;
        cin >> num >> dir;
        for (int i = 1; i <= 4; i++) vis[i] = false;
        spread(num, dir);
    }

    int ans = 0;
    for (int i = 1; i <= 4; i++)
        ans += (gears[i][0] - '0') * (int)pow(2, i - 1);
    cout << ans << '\n';

    return 0;
}