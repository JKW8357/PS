#include <bits/stdc++.h>
using namespace std;

const int MX = 1000;
const int MOD = (int)1e9 + 3;
int dp[MX + 5][MX + 5];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, k;
    cin >> n >> k;

    for (int i = 1; i <= n; i++) {
        dp[i][1] = i;
        dp[i][0] = 1;
    }

    for (int i = 2; i <= n - 1; i++)
        for (int j = 2; j <= k; j++)
            dp[i][j] = (dp[i - 1][j] + dp[i - 2][j - 1]) % MOD;
    
    dp[n][k] = (dp[n - 1][k] + dp[n - 3][k - 1]) % MOD;
    cout << dp[n][k] << '\n';
    
    return 0;
}