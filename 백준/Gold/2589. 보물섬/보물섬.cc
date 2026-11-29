#include <bits/stdc++.h>
using namespace std;

typedef pair<int, int> pii;
const int MX = 50;

int r, c;
string board[MX + 5];
int dis[MX + 5][MX + 5];
int dx[4] = { 1, 0, -1, 0 };
int dy[4] = { 0, 1, 0, -1 };

int bfs(int x, int y) {
	queue<pii> q;
	q.push({ x, y });
	dis[x][y] = 0;

	int mx = 0;
	while (!q.empty()) {
		auto [cx, cy] = q.front(); q.pop();
		for (int dir = 0; dir < 4; dir++) {
			int nx = cx + dx[dir];
			int ny = cy + dy[dir];
			if (nx < 0 || nx >= r || ny < 0 || ny >= c) continue;
			if (dis[nx][ny] != -1 || board[nx][ny] == 'W') continue;
			dis[nx][ny] = dis[cx][cy] + 1;
			q.push({ nx, ny });
			mx = max(mx, dis[nx][ny]);
		}
	}

	return mx;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);

	cin >> r >> c;
	int ans = 0;

	for (int i = 0; i < r; i++) cin >> board[i];
	for (int i = 0; i < r; i++) {
		for (int j = 0; j < c; j++) {
			if (board[i][j] == 'L') {
				for (int k = 0; k < r; k++)
					fill(dis[k], dis[k] + c, -1);
				ans = max(ans, bfs(i, j));
			}
		}
	}

	cout << ans << '\n';
	return 0;
}