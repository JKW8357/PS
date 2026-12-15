#include <bits/stdc++.h>
using namespace std;

int c1[8] = { 0, 500, 300, 200, 50, 30, 10, 0 };
int p1[7] = { 0, 1, 3, 6, 10, 15, 21 };
int c2[7] = { 0, 512, 256, 128, 64, 32, 0 };
int p2[6] = { 0, 1, 3, 7, 15, 31 };

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int t; cin >> t;
    while (t--) {
        int a, b;
        cin >> a >> b;

        int i1 = lower_bound(p1, p1 + 7, a) - p1;
        int i2 = lower_bound(p2, p2 + 6, b) - p2;

        int sum = (c1[i1] + c2[i2]) * 10000;
        cout << sum << '\n';
    }

    return 0;
}