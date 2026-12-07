#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n; cin >> n;
    if (n <= 2) {
        cout << n << '\n';
        return 0;
    }

    int a = 1, b = 2, c = 3;
    for (int i = 3; i <= n; i++) {
        c = (a + b) % 10;
        a = b;
        b = c;
    }

    cout << c << '\n';
    return 0;
}