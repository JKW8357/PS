#include <bits/stdc++.h>
using namespace std;

const int MOD = 10007;
const int MX = 52;
int dp[MX + 5][MX + 5];

int bino(int n, int k) {
    for (int i = 0; i <= n; i++) {
        for (int j = 0; j <= min(i, k); j++) {
            if (dp[i][j] != 0) continue;
            if (j == 0 || j == i) dp[i][j] = 1;
            else dp[i][j] = (dp[i - 1][j - 1] + dp[i - 1][j]) % MOD;
        }
    }
    return dp[n][k];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n; cin >> n;
    int ans = 0;
    for (int i = 1; i <= 13 && n - 4 * i >= 0; i++) {
        int term = bino(13, i) * bino(52 - 4 * i, n - 4 * i) % MOD;
        if (i % 2) ans = (ans + term) % MOD;
        else ans = (ans - term + MOD) % MOD;
    }

    cout << ans << '\n';
    return 0;
}