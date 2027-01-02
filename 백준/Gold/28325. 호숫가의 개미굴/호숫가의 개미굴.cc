#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll MX = 250000;

int n;
ll arr[MX + 5];
ll dp[MX + 5][2];

ll solve(bool first) {
    dp[1][0] = first ? LLONG_MIN : arr[1];
    dp[1][1] = first ? 1 : LLONG_MIN;

    for (int i = 2; i <= n; i++) {
        dp[i][0] = max(dp[i - 1][0], dp[i - 1][1]) + arr[i];
        dp[i][1] = dp[i - 1][0] + 1;
    }

    return first ? dp[n][0] : max(dp[n][0], dp[n][1]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> n;
    for (int i = 1; i <= n; i++) cin >> arr[i];

    ll ans = max(solve(true), solve(false));
    cout << ans << '\n';

    return 0;
}