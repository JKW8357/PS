#include <bits/stdc++.h>
using namespace std;

using pii = pair<int, int>;

int r, c, k;
vector<vector<int>> a(3, vector<int>(3, 0));

void transpose() {
    int rsz = (int)a.size(), csz = 0;
    for (auto& v : a) csz = max(csz, (int)v.size());
    int sz = max(rsz, csz);

    a.resize(sz);
    for (auto& v : a) v.resize(sz, 0);

    for (int i = 0; i < sz; i++)
        for (int j = 0; j < i; j++)
            swap(a[i][j], a[j][i]);

    a.resize(csz);
    for (auto& v : a) v.resize(rsz, 0);
}

void row() {
    int sz = 0;
    for (auto& v : a) {
        map<int, int> m;
        for (int num : v)
            if (num != 0) m[num]++;

        vector<pii> tmp1;
        for (auto& [num, cnt] : m) tmp1.push_back({ cnt, num });
        sort(tmp1.begin(), tmp1.end());
        
        vector<int> tmp2;
        for (auto& [cnt, num] :tmp1) {
            tmp2.push_back(num);
            tmp2.push_back(cnt);
        }

        v = move(tmp2);
        sz = max(sz, (int)v.size());
    }

    for (auto& v : a) v.resize(min(sz, 100));
}

void col() {
    transpose();
    row();
    transpose();
}


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> r >> c >> k;
    r--; c--;

    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            cin >> a[i][j];

    for (int t = 0; t <= 100; t++) {
        int rsz = (int)a.size(), csz = 0;
        for (auto& v : a) csz = max(csz, (int)v.size());

        if (r < rsz && c < csz && a[r][c] == k) {
            cout << t << '\n';
            return 0;
        }

        if (rsz >= csz) row();
        else col();
    }

    cout << -1 << '\n';
    return 0;
}