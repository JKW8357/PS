#include <bits/stdc++.h>
using namespace std;

typedef pair<int, int> pii;
const int MX = 1000;

int n;
string board[MX + 5];
int dis[MX + 5][MX + 5];
int dx[4] = { 1, 0, -1, 0 };
int dy[4] = { 0, 1, 0, -1 };

int bfs(int x, int y) {
	queue<pii> q;
	q.push({ x, y });
	dis[x][y] = 0;

	while (!q.empty()) {
		auto [cx, cy] = q.front(); q.pop();
		if (board[cx][cy] == 'K') return dis[cx][cy];

		for (int dir = 0; dir < 4; dir++) {
			for (int i = 1; i < n; i++) {
				int nx = cx + dx[dir] * i;
				int ny = cy + dy[dir] * i;
				int nd = dis[cx][cy] + 1;

				if (nx < 0 || nx >= n || ny < 0 || ny >= n || board[nx][ny] == 'B') break;

				if (dis[nx][ny] == -1) {
					dis[nx][ny] = nd;
					q.push({ nx, ny });
				}
				else if (dis[nx][ny] < nd) break;

				if (board[nx][ny] == 'W' || board[nx][ny] == 'K') break;
			}
		}
	}

	return -1;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);

	cin >> n;
	int sx = -1, sy = -1;

	for (int i = 0; i < n; i++) {
		cin >> board[i];
		for (int j = 0; j < n; j++) {
			if (board[i][j] == 'R') {
				sx = i;
				sy = j;
			}
		}
	}

	for (int k = 0; k < n; k++)
		fill(dis[k], dis[k] + n, -1);

	cout << bfs(sx, sy) << '\n';
	return 0;
}