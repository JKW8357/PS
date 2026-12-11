#include <bits/stdc++.h>
using namespace std;

typedef pair<int, int> pii;
stack<pii> st;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int h, w;
    cin >> h >> w;

    int water = 0;
    for (int idx = 1; idx <= w; idx++)  {
        int cur; cin >> cur;

        while (!st.empty() && st.top().first <= cur) {
            auto [end, eidx] = st.top(); st.pop();
            if (st.empty()) break;
            auto [start, sidx] = st.top();
            water += (min(start, cur) - end) * (idx - sidx - 1);
        }
        
        st.push({ cur, idx });
    }

    cout << water << '\n';
    return 0;
}