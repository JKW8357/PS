#include <bits/stdc++.h>
using namespace std;

const int MX = 100000;
int a[MX + 5];
int b;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n; cin >> n;
    for (int i = 0; i < n; i++) cin >> a[i];

    int mnAbs = INT_MAX;
    int l = 0, r = n - 1;

    while (l < r) {
        int sum = a[l] + a[r];
        if (mnAbs > abs(sum)) {
            mnAbs = abs(sum);
            b = a[l] + a[r];
        }

        if (sum < 0) l++;
        else if (sum > 0) r--;
        else break;
    }

    cout << b << '\n';
    return 0;
}