#include <bits/stdc++.h>
using namespace std;

const int MX = 128;
int arr[MX + 5][MX + 5];
int k, a, b;
int idx = 0;

bool check(int x, int y, int h) { 
    for (int i = x; i < x + h; i++)
        for (int j = y; j < y + h; j++)
            if (arr[i][j] != 0) return false;
    return true;
}

void solve(int x, int y, int k) {
    idx++;

    int h = k / 2;
    if (check(x, y, h)) arr[x + h - 1][y + h - 1] = idx;
    if (check(x + h, y, h)) arr[x + h][y + h - 1] = idx;
    if (check(x, y + h, h)) arr[x + h - 1][y + h] = idx;
    if (check(x + h, y + h, h)) arr[x + h][y + h] = idx;

    if (k == 2) return;

    solve(x, y, h);
    solve(x + h, y, h);
    solve(x, y + h, h);
    solve(x + h, y + h, h);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> k >> b >> a;
    k = 1 << k;
    a = k - a; b -= 1;
    arr[a][b] = -1;

    solve(0, 0, k);
    
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++)
            cout << arr[i][j] << ' ';
        cout << '\n';
    }

    return 0;
}