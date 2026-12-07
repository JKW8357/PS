#include <bits/stdc++.h>
using namespace std;

const int MX = 100000;
int dp[MX + 5];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n; cin >> n;
    dp[1] = 1, dp[2] = 1, dp[3] = 2, dp[4] = 2, dp[5] = 1, dp[6] = 2, dp[7] = 1;
    for (int i = 8; i <= n; i++)
        dp[i] = min({ dp[i - 1], dp[i - 2], dp[i - 5], dp[i - 7] }) + 1;

    cout << dp[n] << '\n';
    return 0;
}