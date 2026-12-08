#include <bits/stdc++.h>
using namespace std;

const int MX = 5000;
int ans[2][MX + 5];

void solve(int n, int s) {
    if (n == 0) return;
    if (n == 1) {
        ans[0][s] = ans[1][s] = 1;
        return;
    }

    ans[0][s] = ans[1][s + n - 1] = n;
    ans[1][s] = ans[0][s + n - 2] = n - 1;
    ans[0][s + 1] = ans[0][s + n - 1] = n - 2;
    ans[1][s + 1] = ans[1][s + n - 2] = n - 3;

    solve(n - 4, s + 2);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n; cin >> n;
    if (n % 4 == 2 || n % 4 == 3) {
        cout << -1 << '\n';
        return 0;
    }

    solve(n, 0);
    
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < n; j++) 
            cout << ans[i][j] << ' ';
        cout << '\n';
    }

    return 0;
}