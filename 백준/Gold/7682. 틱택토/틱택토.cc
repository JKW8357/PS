#include <bits/stdc++.h>
using namespace std;

bool win(char p, const string& s) {
    for (int i = 0; i < 3; i++) {
        if (p == s[i] && s[i] == s[i + 3] && s[i + 3] == s[i + 6]) return true;
        if (p == s[3 * i] && s[3 * i] == s[3 * i + 1] && s[3 * i + 1] == s[3 * i + 2]) return true;
    }
    if (p == s[0] && s[0] == s[4] && s[4] == s[8]) return true;
    if (p == s[2] && s[2] == s[4] && s[4] == s[6]) return true;
    return false;
}

bool check(const string& s) {
    int x = 0, o = 0;
    for (char c : s) {
        if (c == 'X') x++;
        if (c == 'O') o++;
    }

    if (x < o || x - o > 1) return false;
    if (win('X', s) && win('O', s)) return false;
    else if (win('X', s)) return x - o == 1;
    else if (win('O', s)) return x == o;
    return (x == 5 && o == 4);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    string s;
    while (cin >> s && s != "end")
        cout << (check(s) ? "valid\n" : "invalid\n");

    return 0;
}