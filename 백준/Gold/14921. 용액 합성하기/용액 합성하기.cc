#include <bits/stdc++.h>
using namespace std;

const int MX = 100000;
int a[MX + 5];
int b;
int mnAbs = INT_MAX;

void update(int sum) {
    if (mnAbs > abs(sum)) {
        mnAbs = abs(sum);
        b = sum;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n; cin >> n;
    for (int i = 0; i < n; i++) cin >> a[i];

    for (int i = 0; i < n - 1; i++) {
        int j = lower_bound(a + i + 1, a + n, -a[i]) - a;
        if (j < n) update(a[i] + a[j]);
        if (j > i + 1) update(a[i] + a[j - 1]);
    }

    cout << b << '\n';
    return 0;
}