#include <bits/stdc++.h>
using namespace std;

const int MX = 100;
int arr[MX + 5];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int t; cin >> t;
    while (t--) {
        int n; cin >> n;
        for (int i = 0; i < n; i++) cin >> arr[i];
        cout << accumulate(arr, arr + n, 0) << '\n';
    }

    return 0;
}