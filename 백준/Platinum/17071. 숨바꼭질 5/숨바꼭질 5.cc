#include <bits/stdc++.h>
using namespace std;

typedef pair<int, int> pii;

const int MX = 500000;
int dis[MX + 5][2];

void bfs(int n) {
	queue<pii> q;
	q.push({ n, 0 });
	dis[n][0] = 0;

	while (!q.empty()) {
		auto [cur, ct] = q.front(); q.pop();
		for (int nxt : {cur - 1, cur + 1, cur * 2}) {
			int nt = ct + 1;
			if (nxt < 0 || nxt > MX || dis[nxt][nt % 2] != -1) continue;
			dis[nxt][nt % 2] = nt;
			q.push({ nxt, nt });
		}
	}
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

	int n, k;
	cin >> n >> k;
	for (int i = 0; i <= MX; i++) dis[i][0] = dis[i][1] = -1;

	bfs(n);

	int t = 0, ans = -1;
	while (k <= MX) {
		if (dis[k][t % 2] != -1 && dis[k][t % 2] <= t) {
			ans = t;
			break;
		}
		k += ++t;
	}

	cout << ans << '\n';
    return 0;
}