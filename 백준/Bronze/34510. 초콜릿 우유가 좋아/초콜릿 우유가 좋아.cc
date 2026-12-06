#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    long long h1, h2, h3, n;
    cin >> h1 >> h2 >> h3 >> n;
    cout << n % 2 * h1 + (n + 1) / 2 * h2 + n * h3 << '\n';

    return 0;
}