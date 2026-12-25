#include <bits/stdc++.h>
using namespace std;

int n; string s;
string board[5];
string number[5];
string patterns[10] = {
    "####.##.##.####",
    "#####",
    "###..#####..###",
    "###..####..####",
    "#.##.####..#..#",
    "####..###..####",
    "####..####.####",
    "###..#..#..#..#",
    "####.#####.####",
    "####.####..####"
};

bool check(int sy, bool isOne) {
    int w = (isOne ? 1 : 3);
    if (sy + w > n / 5) return false;

    for (int i = 0; i < 5; i++)
        for (int j = 0; j < w; j++)
            if (board[i][sy + j] != number[i][j])
                return false;

    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> n >> s;
    for (int i = 0; i < 5; i++) 
        board[i] = s.substr(n / 5 * i, n / 5);
    
    for (int j = 0; j < n / 5; j++) {
        if (board[0][j] == '.') continue;
        for (int num : {0, 2, 3, 4, 5, 6, 7, 8, 9, 1}) {
            bool isOne = (num == 1);
            int sz = (int)patterns[num].size();

            for (int i = 0; i < 5; i++)
                number[i] = patterns[num].substr(sz / 5 * i, sz / 5);

            if (!check(j, isOne)) continue;
            j += (isOne ? 1 : 3);
            cout << num;

            break;
        }
    }

    return 0;
}