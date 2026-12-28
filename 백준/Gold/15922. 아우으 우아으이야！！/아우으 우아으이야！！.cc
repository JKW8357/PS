#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using pll = pair<ll, ll>;

vector<pll> lines;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n; cin >> n;
    for (int i = 0; i < n; i++) {
        ll st, en;
        cin >> st >> en;
        lines.push_back({ st, en });
    }

    sort(lines.begin(), lines.end());

    ll total = 0;
    auto& [s, e] = lines[0];
    for (int i = 1; i < (int)lines.size(); i++) {
        auto& [curS, curE] = lines[i];
        if (curS <= e) e = max(e, curE);
        else {
            total += (e - s);
            s = curS;
            e = curE;
        }
    }

    total += (e - s);
    cout << total << '\n';

    return 0;
}