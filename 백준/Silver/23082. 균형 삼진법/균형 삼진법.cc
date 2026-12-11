#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n; cin >> n;
    string res;

    do {
        int q = n / 3, r = n % 3;
        if (r == 2) {
            q += 1;
            r -= 3;
        }
        if (r == -2) {
            q -= 1;
            r += 3;
        }
        res += (r == -1 ? 'T' : r + '0');
        n = q;
    } while (n != 0);

    reverse(res.begin(), res.end());
    cout << res << '\n';

    return 0;
}