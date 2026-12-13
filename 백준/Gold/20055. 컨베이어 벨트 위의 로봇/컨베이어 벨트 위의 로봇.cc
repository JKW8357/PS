#include <bits/stdc++.h>
using namespace std;

const int MX = 100;
int belt[2 * MX + 5];
bool robot[2 * MX + 5];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= 2 * n; i++) cin >> belt[i];

    int lv = 1;
    while (true) {
        int tmp = belt[2 * n];
        for (int i = 2 * n; i >= 1; i--) {
            belt[i] = belt[i - 1];
            robot[i] = robot[i - 1];
        }
        belt[1] = tmp;
        if (robot[n]) robot[n] = false;

        for (int i = n - 1; i >= 2; i--) {
            if (robot[i] && !robot[i + 1] && belt[i + 1]) {
                swap(robot[i], robot[i + 1]);
                if (--belt[i + 1] == 0) k--;
            }
        }
        if (robot[n]) robot[n] = false;

        if (belt[1]) {
            robot[1] = true;
            if (--belt[1] == 0) k--;
        }

        if (k <= 0) break;
        lv++;
    }

    cout << lv << '\n';
    return 0;
}