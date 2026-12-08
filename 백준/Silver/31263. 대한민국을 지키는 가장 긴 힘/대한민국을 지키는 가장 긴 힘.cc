#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n; string s;
    cin >> n >> s;

    int idx = (int)s.size() - 1;
    int cnt = 0;

    while (idx >= 0) {
        int a = 0, b = 0, c = 0;
        if (idx >= 2) a = s[idx - 2] - '0';
        if (idx >= 1) b = s[idx - 1] - '0';
        c = s[idx] - '0';

        int num = 100 * a + 10 * b + c;
        if (a != 0 && num <= 641) idx -= 3;
        else if (b != 0) idx -= 2;
        else idx -= 1;
        
        cnt++;
    }

    cout << cnt << '\n';
    return 0;
}