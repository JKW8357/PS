#include <bits/stdc++.h>
using namespace std;

const int MX = 2000000;
set<int> sq;

void seq1(int n, int num, bool flag) {
    while (n--) {
        cout << num << ' ';
        num = flag ? num + n : num - n;
        flag = !flag;
    }
}

void seq2(int n, int d, int num, bool flag1, bool flag2) {
    while (n--) {
        cout << num << ' ';
        if (flag2) d += 2;
        else d -= 2;
        num = flag1 ? num + d : num - d;
        flag1 = !flag1;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    for (int i = 1; i * i <= MX; i++) sq.insert(i * i);

    int t; cin >> t;
    while (t--) {
        int n; cin >> n;
        if (sq.contains(n)) seq1(n, 1, true);
        else if (sq.contains(n + 1)) {
            seq2(n / 2, n, 1, true, false);
            if (n % 2) {
                cout << n / 2 + 1 << ' ';
                seq2(n / 2, 1, n / 2 + 2, false, true);
            }
            else seq2(n / 2, 0, n / 2 + 2, false, true);
        }
        else seq1(n, n, false);
        cout << '\n';
    }

    return 0;
}