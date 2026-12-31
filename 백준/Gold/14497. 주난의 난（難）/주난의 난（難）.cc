#include <bits/stdc++.h>
using namespace std;

using tup = tuple<int, int, int>;
const int INF = (int)1e9;

int n, m;
int sx, sy, ex, ey;
vector<string> board;
int dx[4] = { 0, 1, 0, -1 };
int dy[4] = { 1, 0, -1, 0 };

int bfs01() {
	deque<tup> dq;
	vector<vector<int>> dis(n, vector<int>(m, INF));
	dq.push_front({ 0, sx, sy });
	dis[sx][sy] = 0;

	while (!dq.empty()) {
		auto [cw, cx, cy] = dq.front(); dq.pop_front();
		if (dis[cx][cy] != cw) continue;
		if (cx == ex && cy == ey) return cw;

		for (int dir = 0; dir < 4; dir++) {
			int nx = cx + dx[dir];
			int ny = cy + dy[dir];
			if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;

			int cost = int(board[nx][ny] == '1' || board[nx][ny] == '#');
			int nw = cw + cost;
			if (dis[nx][ny] <= nw) continue;

			dis[nx][ny] = nw;
			if (cost == 0) dq.push_front({ nw, nx, ny });
			else dq.push_back({ nw, nx, ny });
		}
	}

	return -1;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);

	cin >> n >> m;
	cin >> sx >> sy >> ex >> ey;
	sx--; sy--; ex--; ey--;

	board.assign(n, string());
	for (int i = 0; i < n; i++) cin >> board[i];

	int ans = bfs01();
	cout << ans << '\n';	

	return 0;
}