#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    ll n, k;
    cin >> n >> k;
   
    ll tmp = 9, digit = 1, num = 1, len = 0;
    while (k > tmp * digit) {
        n -= tmp;
        k -= tmp * digit;
        len += (9 * (ll)pow(10, digit - 1) - tmp) * digit;
        tmp *= 10;
        num *= 10;
        digit++;
    }

    len += n * digit;
    if (len < k) {
        cout << -1 << '\n';
        return 0;
    }

    num += (k - 1) / digit;
    string ans = to_string(num);
    cout << ans[(k + digit - 1) % digit] << '\n';

    return 0;
}