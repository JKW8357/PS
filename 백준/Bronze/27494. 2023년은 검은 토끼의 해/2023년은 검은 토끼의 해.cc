#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, idx; cin >> n;
    int cnt = 0;

    for (int i = 2023; i <= n; i++) {
        idx = 0;
        string y = to_string(i);
        for (char& c : y)
            if (c == "2023"[idx]) idx++;
        if (idx == 4) cnt++;
    }
    cout << cnt << '\n';

    return 0;
}