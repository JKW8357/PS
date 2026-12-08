#include <bits/stdc++.h>
using namespace std;

stack<pair<int, int>> st;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int score = 0;
    int n; cin >> n;
    while (n--) {
        int q; cin >> q;
        if (q == 0) {
            if (st.empty()) continue;
            auto [a, t] = st.top(); st.pop();
            if (t == 1) score += a;
            else st.push({ a, t - 1 });
            continue;
        }

        int a, t;
        cin >> a >> t;
        if (t == 1) score += a;
        else st.push({ a, t - 1 });
    }

    cout << score << '\n';
    return 0;
}