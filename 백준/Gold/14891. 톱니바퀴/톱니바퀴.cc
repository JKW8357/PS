#include <bits/stdc++.h>
using namespace std;

string gears[5];
bool spinned[5];
int direction[5];

void spin(int num, int dir) {
    string tmp = gears[num];
    for (int i = 0; i < 8; i++) tmp[i] = gears[num][(i - dir + 8) % 8];
    gears[num] = tmp;
}

void spread(int cur, int dir) {
    fill(spinned, spinned + 5, false);
    fill(direction, direction + 5, 0);

    spinned[cur] = true;
    direction[cur] = dir;

    for (int l = cur - 1; l >= 1; l--) {
        if (gears[l][2] == gears[l + 1][6]) break;
        spinned[l] = true;
        direction[l] = -direction[l + 1];
    }
    
    for (int r = cur + 1; r <= 4; r++) {
        if (gears[r][6] == gears[r - 1][2]) break;
        spinned[r] = true;
        direction[r] = -direction[r - 1];
    }

    for (int i = 1; i <= 4; i++)
        if (spinned[i]) spin(i, direction[i]);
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
        spread(num, dir);
    }

    int ans = 0;
    for (int i = 1; i <= 4; i++)
        ans += (gears[i][0] - '0') * (int)pow(2, i - 1);
    cout << ans << '\n';

    return 0;
}