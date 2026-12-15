#include <bits/stdc++.h>
using namespace std;

const string toy = "toycartoon";

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    string s; cin >> s;
    string t, o, y;
    string cand = toy + "_" + s;

    for (int len1 = (int)s.size(); len1 >= 1; len1--) {
        string prefix = s.substr(0, len1);
        if (toy.find(prefix) == string::npos) continue;

        int idx = (int)toy.find(prefix);
        t = toy.substr(0, idx);
        o = toy.substr(idx, len1);
        y = toy.substr(idx + len1);
        
        string rem = s.substr(len1);
        for (int len2 = (int)rem.size(); len2 >= 1; len2--) {
            string suffix = rem.substr((int)rem.size() - len2, len2);
            if (y.find(suffix) != 0) continue;
            y.erase(0, len2);
        }

        cand = t + s + y;
        break;
    }

    cout << (cand.size() > 20 ? toy : cand) << '\n';
    return 0;
}