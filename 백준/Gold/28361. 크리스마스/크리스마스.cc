#include <bits/stdc++.h>
using namespace std;

const int MX = (int)1e6;
int arr[MX + 5];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n; cin >> n;
    cout << n << '\n';
    for (int i = 1; i <= n; i++) arr[i] = i; arr[n + 1] = 1;
    for (int i = 3 - (int)(n % 3 != 2); i <= n; i += 3) swap(arr[i], arr[i + 1]);
    for (int i = 1; i <= n + 1; i++) cout << arr[i] << ' ';

    return 0;
}