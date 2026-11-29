#include <bits/stdc++.h>
using namespace std;

typedef pair<int, int> pii;
const int MX = 1000;
int dis[MX +5][MX + 5];

int bfs(int s) {
	queue<pii> q;
	q.push({1, 0});
	dis[1][0] = 0;

	while (!q.empty()) {
		auto [cur, clip] = q.front(); q.pop();
		if (cur == s) return dis[cur][clip];

		if (dis[cur][cur] == -1) {
			dis[cur][cur] = dis[cur][clip] + 1;
			q.push({ cur, cur });
		}

		if (clip != 0 && cur + clip <= MX && dis[cur + clip][clip] == -1) {
			dis[cur + clip][clip] = dis[cur][clip] + 1;
			q.push({ cur + clip, clip });
		}

		if (cur > 1 && dis[cur - 1][clip] == -1) {
			dis[cur - 1][clip] = dis[cur][clip] + 1;
			q.push({ cur - 1, clip });
		}
	}
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

	int s; cin >> s;
	for (int i = 0; i <= MX; i++) fill(dis[i], dis[i] + MX + 1, -1);
	int ans = bfs(s);
	cout << ans << '\n';

    return 0;
}