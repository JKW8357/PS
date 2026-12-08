#include <bits/stdc++.h>
using namespace std;

deque<char> dq;
stack<int> st;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n; cin >> n;
    while (n--) {
        int q; cin >> q;
        if (q == 1) {
            char c; cin >> c;
            dq.push_back(c);
            st.push(1);
        }

        else if (q == 2) {
            char c; cin >> c;
            dq.push_front(c);
            st.push(0);
        }

        else {
            if (st.empty()) continue;
            if (st.top() == 0) dq.pop_front();
            else dq.pop_back();
            st.pop();
        }
    }

    if (st.empty()) cout << 0 << '\n';
    else for (char c : dq) cout << c;

    return 0;
}