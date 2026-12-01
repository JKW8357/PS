#include <bits/stdc++.h>
using namespace std;

typedef pair<int, int> pii;
typedef tuple<int, int, int> tp;
const int MX = 50;

int n, m, g, r;
int board[MX + 5][MX + 5];
int dis[MX + 5][MX + 5][2];
bool flowers[MX + 5][MX + 5];
vector<pii> st;

int dx[4] = { 1, 0, -1, 0 };
int dy[4] = { 0, 1, 0, -1 };

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);

	cin >> n >> m >> g >> r;
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < m; j++) {
			cin >> board[i][j];
			if (board[i][j] == 2) st.push_back({ i, j });
		}
	}

	vector<char> mask((int)st.size(), ' ');
	fill(mask.begin(), mask.begin() + g, 'G');
	fill(mask.begin() + g, mask.begin() + r + g, 'R');
	sort(mask.begin(), mask.end());

	int ans = 0;
	do {
		for (int i = 0; i < n; i++) {
			fill(flowers[i], flowers[i] + m, false);
			for (int j = 0; j < m; j++)
				fill(dis[i][j], dis[i][j] + 2, -1);
		}

		queue<tp> q;
		for (int idx = 0; idx < (int)st.size(); idx++) {
			auto [x, y] = st[idx];
			if (mask[idx] == 'G') {
				q.push({ x, y, 0 });
				dis[x][y][0] = 0;
			}
			if (mask[idx] == 'R') {
				q.push({ x, y, 1 });
				dis[x][y][1] = 0;
			}
		}

		int cnt = 0;
		while (!q.empty()) {
			auto [cx, cy, color] = q.front(); q.pop();
			if (flowers[cx][cy]) continue;

			for (int dir = 0; dir < 4; dir++) {
				int nx = cx + dx[dir];
				int ny = cy + dy[dir];
				if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
				if (board[nx][ny] == 0 || flowers[nx][ny]) continue;
				if (dis[nx][ny][color] != -1) continue;
				if (dis[nx][ny][1 - color] != -1) {
					if (dis[nx][ny][1 - color] == dis[cx][cy][color] + 1) {
						flowers[nx][ny] = true;
						cnt++;
					}
					continue;
				}
				
				q.push({ nx, ny, color });
				dis[nx][ny][color] = dis[cx][cy][color] + 1;
			}
		}

		ans = max(ans, cnt);
	} while (next_permutation(mask.begin(), mask.end()));

	cout << ans << '\n';
	return 0;
}