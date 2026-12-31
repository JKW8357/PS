#include <bits/stdc++.h>
using namespace std;

using tup = tuple<int, int, int>;

int h, w;
int sx, sy, ex, ey;
const int INF = (int)1e9;
int dx[8] = { -1, 0, 1, 1, 1, 0, -1, -1 };
int dy[8] = { 1, 1, 1, 0, -1, -1, -1, 0 };
vector<string> board;

int dijkstra() {
	priority_queue<tup, vector<tup>, greater<tup>> pq;
	vector<vector<int>> dis(h, vector<int>(w, INF));
	dis[sx][sy] = 0;
	pq.push({ dis[sx][sy], sx, sy });

	while (!pq.empty()) {
		auto [cw, cx, cy] = pq.top(); pq.pop();
		if (dis[cx][cy] != cw) continue;
		for (int dir = 0; dir < 8; dir++) {
			int nx = cx + dx[dir];
			int ny = cy + dy[dir];

			if (nx < 0 || nx >= h || ny < 0 || ny >= w) continue;
			if (board[nx][ny] == '#') continue;
            
            int cost = (int)(dy[dir] != 1);
			int nw = dis[cx][cy] + cost;
			if (dis[nx][ny] > nw) {
				dis[nx][ny] = nw;
				pq.push({ dis[nx][ny], nx, ny });
			}
		}
	}

	return dis[ex][ey] != INF ? dis[ex][ey] : -1;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);

	cin >> h >> w;
	board.assign(h, string());
    
	for (int i = 0; i < h; i++) cin >> board[i];
	for (int i = 0; i < h; i++) {
		for (int j = 0; j < w; j++) {
			if (board[i][j] == 'K') { sx = i; sy = j; }
			if (board[i][j] == '*') { ex = i; ey = j; }
		}
	}

	int ans = dijkstra();
	cout << ans << '\n';

	return 0;
}