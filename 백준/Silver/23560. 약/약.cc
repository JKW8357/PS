#include <bits/stdc++.h>
using namespace std;

const int MX = 15;
int dp[MX + 5];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n; cin >> n;

    dp[0] = 1, dp[1] = 2;
    for (int i = 2; i <= n; i++)
        for (int j = 0; j <= i - 1; j++)
            dp[i] += 2 * dp[j];

    cout << dp[n] << '\n';
    return 0;
}