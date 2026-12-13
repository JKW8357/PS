#include <bits/stdc++.h>
using namespace std;

typedef tuple<int, int, int> tp;
const int MX = 50;

int ans = INT_MAX;
int n, m, k;
vector<vector<int>> arr;
vector<tp> query;
vector<int> perm;

void rotate(vector<vector<int>>& arr, const tp& q) {
    auto [r, c, s] = q;
    
    for (int a = 1; a <= s; a++) {
        int tmp = arr[r - a][c - a];

        for (int i = r - a; i < r + a; i++) arr[i][c - a] = arr[i + 1][c - a];
        for (int j = c - a; j < c + a; j++) arr[r + a][j] = arr[r + a][j + 1];
        for (int i = r + a; i > r - a; i--) arr[i][c + a] = arr[i - 1][c + a];
        for (int j = c + a; j > c - a + 1; j--) arr[r - a][j] = arr[r - a][j - 1];

        arr[r - a][c - a + 1] = tmp;
    }
}

void solve(const vector<vector<int>>& arr, int idx) {
    if (idx == k) {
        for (int i = 1; i <= n; i++)
            ans = min(ans, accumulate(arr[i].begin(), arr[i].end(), 0));
        return;
    }

    vector<vector<int>> newArr(arr);
    rotate(newArr, query[perm[idx]]);
    solve(newArr, idx + 1);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> n >> m >> k;
    arr.resize(n + 1, vector<int>(m + 1, 0));

    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            cin >> arr[i][j];

    for (int i = 0; i < k; i++) {
        int r, c, s;
        cin >> r >> c >> s;
        query.push_back({ r, c, s });
        perm.push_back(i);
    }

    do { solve(arr, 0); } while (next_permutation(perm.begin(), perm.end()));

    cout << ans << '\n';
    return 0;
}