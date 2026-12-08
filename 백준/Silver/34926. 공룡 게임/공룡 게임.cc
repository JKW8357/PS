#include <bits/stdc++.h>
using namespace std;

const int MX = (int)1e6;
bool dp[MX + 5];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, k; string s;
    cin >> n >> k >> s;

    dp[0] = true;
    for (int i = 1; i < k; i++) dp[i] = dp[i - 1] && (s[i] != '#');
    for (int i = k; i < n; i++) dp[i] = (dp[i - k] || dp[i - 1]) && (s[i] != '#');
    cout << (dp[n - 1] ? "YES\n" : "NO\n");

    return 0;
}