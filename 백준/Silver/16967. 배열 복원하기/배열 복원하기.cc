#include <bits/stdc++.h>
using namespace std;

const int MX = 1000;
int arr[MX + 5][MX + 5];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int h, w, x, y;
    cin >> h >> w >> x >> y;
    for (int i = 0; i < h + x; i++)
        for (int j = 0; j < w + y; j++)
            cin >> arr[i][j];

    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w; j++) {
            if (i >= x && j >= y) arr[i][j] -= arr[i - x][j - y];
            cout << arr[i][j] << ' ';
        }
        cout << '\n';
    }

    return 0;
}