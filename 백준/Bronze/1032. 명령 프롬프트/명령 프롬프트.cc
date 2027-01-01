#include <bits/stdc++.h>
using namespace std;

const int MX = 50;
set<char> s[MX + 5];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n; cin >> n;
    int sz = 0;
    while (n--) {
        string str; cin >> str;
        sz = (int)str.size();
        for (int i = 0; i < sz; i++) s[i].insert(str[i]);
    }

    for (int i = 0; i < sz; i++)
        cout << (s[i].size() == 1 ? *s[i].begin() : '?');

    return 0;
}