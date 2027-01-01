#include <bits/stdc++.h>
using namespace std;

const int mapping[26] = { 3, 2, 1, 2, 3, 3, 2, 3, 3, 2, 2, 1, 2, 2, 1, 2, 2, 2, 1, 2, 1, 1, 1, 2, 2, 1 };

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    string s1, s2;
    cin >> s1 >> s2;
    int sz = (int)s1.size();
    
    vector<int> v;
    for (int i = 0; i < sz; i++) {
        v.push_back(mapping[s1[i] - 'A']);
        v.push_back(mapping[s2[i] - 'A']);
    }

    while (v.size() > 2) {
        vector<int> tmp;
        sz = (int)v.size();
        for (int i = 0; i < sz - 1; i++)
            tmp.push_back((v[i] + v[i + 1]) % 10);
        v = move(tmp);
    }

    cout << v[0] << v[1] << '\n';
    return 0;
}