#include <bits/stdc++.h>
using namespace std;

vector<string> v;
map<string, bool> m;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int t; cin >> t; cin.ignore();
    while (t--) {
        v.clear(); m.clear();
        string line; getline(cin, line);
        stringstream ss(line); string sound;
        while (ss >> sound) v.push_back(sound);

        while (getline(cin, line)) {
            if (line == "what does the fox say?") break;
            ss.clear(); ss.str(line);
            string animal, goes, sound;
            ss >> animal >> goes >> sound;
            m[sound] = true;
        }

        for (auto& sound : v)
            if (!m[sound]) cout << sound << ' ';
    }

    return 0;
}