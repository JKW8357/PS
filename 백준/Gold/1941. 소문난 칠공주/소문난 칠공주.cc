#include <bits/stdc++.h>
using namespace std;

typedef pair<int, int> pii;

int ans = 0;
string board[5];
bool isSelected[25];
bool vis[5][5];
int dx[4] = { 1, 0, -1, 0 };
int dy[4] = { 0, 1, 0, -1 };

void bfs(int x, int y) {
	queue<pii> q;
	q.push({ x, y });
	vis[x][y] = true;

	int lds = (int)(board[x][y] == 'S');
	int cnt = 1;

	while (!q.empty()) {
		auto [cx, cy] = q.front(); q.pop();

		for (int dir = 0; dir < 4; dir++) {
			int nx = cx + dx[dir];
			int ny = cy + dy[dir];
			int nidx = nx * 5 + ny;

			if (nx < 0 || nx >= 5 || ny < 0 || ny >= 5) continue;
			if (vis[nx][ny] || !isSelected[nidx]) continue;

			q.push({ nx, ny });
			vis[nx][ny] = true;

			if (board[nx][ny] == 'S') lds++;
			cnt++;
		}
	}

	if (cnt == 7 && lds >= 4) ans++;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);

	for (int i = 0; i < 5; i++) cin >> board[i];
	fill(isSelected + 18, isSelected + 25, true);

	do {
		for (int i = 0; i < 5; i++)
			fill(vis[i], vis[i] + 5, false);
		for (int idx = 0; idx < 25; idx++) {
			if (isSelected[idx]) {
				int x = idx / 5;
				int y = idx % 5;
				bfs(x, y);
				break;
			}
		}
	} while (next_permutation(isSelected, isSelected + 25));

	cout << ans << '\n';
	return 0;
}