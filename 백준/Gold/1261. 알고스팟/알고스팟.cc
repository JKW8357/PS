#include <bits/stdc++.h>
using namespace std;

using tup = tuple<int, int, int>;
const int INF = (int)1e9;

int n, m;
vector<string> board;
int dx[4] = { 0, 1, 0, -1 };
int dy[4] = { 1, 0, -1, 0 };

int bfs01() {
	deque<tup> dq;
	vector<vector<int>> dis(n, vector<int>(m, INF));
	dq.push_front({ 0, 0, 0 });
	dis[0][0] = 0;

	while (!dq.empty()) {
		auto [cw, cx, cy] = dq.front(); dq.pop_front();
		if (dis[cx][cy] != cw) continue;

		for (int dir = 0; dir < 4; dir++) {
			int nx = cx + dx[dir];
			int ny = cy + dy[dir];
			if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;

			int cost = (board[nx][ny] - '0');
			int nw = dis[cx][cy] + cost;
			if (dis[nx][ny] <= nw) continue;

			dis[nx][ny] = nw;
			if (cost == 0) dq.push_front({ nw, nx, ny });
			else dq.push_back({ nw, nx, ny });
		}
	}

	return dis[n - 1][m - 1] != INF ? dis[n - 1][m - 1] : -1;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);

	cin >> m >> n;
	board.assign(n, string());
	for (int i = 0; i < n; i++) cin >> board[i];

	int ans = bfs01();
	cout << ans << '\n';	

	return 0;
}