#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n; cin >> n;
    if (n == 2) cout << -1 << '\n';
    else if (n == 3) cout << "2 5 29\n";
    else if (n == 4) cout << "2 2 3 17\n";
    else if (n == 5) cout << "2 2 2 3 3\n";
    else if (n == 6) cout << "2 2 3 3 3 5\n";
    else {
        do {
            n -= 3;
            cout << "2 2 2 ";
        } while (n % 2);
        while (n--) cout << "3 ";
    }
 
    return 0;
}