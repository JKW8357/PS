#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n; cin >> n;
    while (n--) {
        int a, b, c;
        cin >> a >> b >> c;
        cout << ((a % 2 + b % 2 + c % 2) % 2 ? "NO\n" : "YES\n");
    }

    return 0;
}