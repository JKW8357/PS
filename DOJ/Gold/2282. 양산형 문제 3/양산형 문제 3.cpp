#include <bits/stdc++.h>
using namespace std;

vector<int> mul = { 6, 15, 10 };

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n; cin >> n;
    int base = 0;

    for (int i = 0; i < n; i++) {
        base++;
        while (!(base % 2 && base % 3 && base % 5)) base++;
        cout << base * mul[i % 3] << ' ';
    }

    return 0;
}