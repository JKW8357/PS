#include <bits/stdc++.h>
using namespace std;

using pii = pair<int, int>;

int n, m, k, r;
vector<pii> scores;

bool check(bool changeToca) {
    auto [toca, others] = scores[0];
    int tocaAvg = (toca + others) / m;
    if (changeToca) tocaAvg = (10000 + others) / m;

    int higher = 0;
    int cannotChange = 0;

    for (int i = 1; i < n; i++) {
        auto [toca, others] = scores[i];
        int avg = (toca + others) / m;
        int newAvg = others / m;

        if (avg > tocaAvg) {
            higher++;
            if (newAvg > tocaAvg) cannotChange++;
        }
    }

    int changed = (int)changeToca + max(0, higher - (k - 1));
    return cannotChange < k && changed <= r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> n >> m >> k >> r;

    for (int i = 0; i < n; i++) {
        int toca; cin >> toca;
        int others = 0;

        for (int j = 0; j < m - 1; j++) {
            int x; cin >> x;
            others += x;
        }

        scores.push_back({ toca, others });
    }

    bool selected = check(false) || check(true);
    cout << (selected ? "Cartoon Cup" : "Cup") << '\n';
}