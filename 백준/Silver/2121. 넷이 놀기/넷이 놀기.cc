#include <bits/stdc++.h>
using namespace std;

using pii = pair<int, int>;
set<pii> s;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, a, b;
    cin >> n >> a >> b;

    while (n--) {
        int x, y;
        cin >> x >> y;
        s.insert({ x, y });
    }

    int ans = 0;
    for (auto& [x, y] : s)
        if (s.count({ x + a, y }) && 
            s.count({ x, y + b }) && 
            s.count({ x + a, y + b })) ans++;
   
    cout << ans << '\n';
    return 0;
}