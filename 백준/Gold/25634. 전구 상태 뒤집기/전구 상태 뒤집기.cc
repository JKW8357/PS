#include <bits/stdc++.h>
using namespace std;

const int MX = 200000;
int arr[MX + 5];
bool toggle[MX + 5];
int diff[MX + 5];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n; cin >> n;
    for (int i = 1; i <= n; i++) cin >> arr[i];
    for (int i = 1; i <= n; i++) cin >> toggle[i];

    int sum = (toggle[1] ? arr[1] : 0);
    diff[1] = (toggle[1] ? -arr[1] : arr[1]);

    for (int i = 2; i <= n; i++) {
        sum += (toggle[i] ? arr[i] : 0);
        diff[i] = max(diff[i - 1], 0) + (toggle[i] ? -arr[i] : arr[i]);
    }

    int diffSum = *max_element(diff + 1, diff + n + 1);
    int ans = sum + diffSum;

    cout << ans << '\n';
    return 0;
}