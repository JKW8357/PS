#include <bits/stdc++.h>
using namespace std;

int w, h, x, y, p;
bool check(int px, int py) {
    bool c1 = px >= x && px <= x + w && py >= y && py <= y + h;
    bool c2 = (px - x) * (px - x) + (py - (y + h / 2)) * (py - (y + h / 2)) <= (h / 2) * (h / 2);
    bool c3 = (px - (x + w)) * (px - (x + w)) + (py - (y + h / 2)) * (py - (y + h / 2)) <= (h / 2) * (h / 2);
    return c1 || c2 || c3;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> w >> h >> x >> y >> p;
    int ans = 0;

    while (p--) {
        int px, py;
        cin >> px >> py;
        if (check(px, py)) ans++;
    }

    cout << ans << '\n';
    return 0;
}