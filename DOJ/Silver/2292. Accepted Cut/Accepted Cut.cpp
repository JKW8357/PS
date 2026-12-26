#include <bits/stdc++.h>
using namespace std;

const int MX = 200000;
int cnt[MX + 5];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, m;
    cin >> n >> m;

    while (n--) {
        int k; cin >> k;
        while (k--) {
            int e; cin >> e;
            cnt[e]++;
        }
    }

    int sum = 0;
    for (int i = 1; i <= m; i++)
        sum += max(cnt[i] - 1, 0);
    cout << sum << '\n';

    return 0;
}