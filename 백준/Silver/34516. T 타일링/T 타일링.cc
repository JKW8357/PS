#include <bits/stdc++.h>
using namespace std;

string pattern[4] = {
    "aaab",
    "dabb",
    "ddcb",
    "dccc"
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n; cin >> n;
    if (n % 4) cout << -1 << '\n';
    else {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++)
                cout << pattern[i % 4][j % 4];
            cout << '\n';
        }
    }

    return 0;
}