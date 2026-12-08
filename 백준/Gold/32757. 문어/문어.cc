#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, k;
    cin >> n >> k;

    int ans = 0;
    if (n > k) {
        if (n % 2) ans = k % 2 ? n - 1 : n;
        else ans = n;
    }

    cout << ans << '\n';
    return 0;
}