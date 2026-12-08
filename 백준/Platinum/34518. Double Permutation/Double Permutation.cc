#include <bits/stdc++.h>
using namespace std;

const int MX = 5000;

int ans[2][MX + 5];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n; cin >> n;
    if (n % 4 == 2 || n % 4 == 3) {
        cout << -1 << '\n';
        return 0;
    }

    else if (n % 4 == 0) {
        for (int j = 0; j < n / 2; j++) {
            ans[0][j] = n - 2 * j;
            ans[1][j] = n - 2 * j - 1;
        }

        for (int j = 0; j < n / 2; j++) {
            if (j % 2 == 0) {
                ans[0][n / 2 + j] = 2 * j + 3;
                ans[1][n / 2 + j] = 2 * j + 1;
            }

            else {
                ans[0][n / 2 + j] = 2 * j;
                ans[1][n / 2 + j] = 2 * j + 2;
            }
        }
    }
    
    else {
        for (int j = 0; j < n / 2; j++) {
            ans[0][j] = n - 2 * j;
            ans[1][j] = n - 2 * j - 1;
        }

        ans[0][n / 2] = 1;
        ans[1][n / 2] = 1;

        for (int j = 0; j < n / 2; j++) {
            if (j % 2 == 0) {
                ans[0][n / 2 + 1 + j] = 2 * j + 4;
                ans[1][n / 2 + 1 + j] = 2 * j + 2;
            }

            else {
                ans[0][n / 2 + 1 + j] = 2 * j + 1;
                ans[1][n / 2 + 1 + j] = 2 * j + 3;
            }
        }
    }
    
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < n; j++) 
            cout << ans[i][j] << ' ';
        cout << '\n';
    }

    return 0;
}