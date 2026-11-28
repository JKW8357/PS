#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    string s; cin >> s;
    bool java = true, cpp = true;

    for (int i = 0; i < (int)s.size(); i++) {
        if (isupper(s[i])) {
            cpp = false;
            if (i == 0) java = false;
        }
        if (s[i] == '_') {
            java = false;
            if (i == 0 || i == (int)s.size() - 1 || s[i - 1] == '_' || s[i + 1] == '_') cpp = false;
        }
    }

    if (!java && !cpp) cout << "Error!\n";
    else if (java) {
        for (int i = 0; i < (int)s.size(); i++) {
            if (isupper(s[i])) cout << '_' << (char)tolower(s[i]);
            else cout << s[i];
        }
    }
    else {
        for (int i = 0; i < (int)s.size(); i++) {
            if (s[i] == '_') cout << (char)toupper(s[++i]);
            else cout << s[i];
        }
    }

    return 0;
}