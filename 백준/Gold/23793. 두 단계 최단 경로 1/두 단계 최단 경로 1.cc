#include <bits/stdc++.h>
using namespace std;

using pii = pair<int, int>;

int n, m;
const int INF = (int)1e9;
vector<vector<pii>> adj;
vector<int> dis;

int dijkstra(int st, int en) {
	priority_queue<pii, vector<pii>, greater<pii>> pq;
	dis.assign(n + 1, INF);
	dis[st] = 0;
	pq.push({ dis[st], st });

	while (!pq.empty()) {
		auto [c, cur] = pq.top(); pq.pop();
		if (dis[cur] != c) continue;
		for (auto [nc, nxt] : adj[cur]) {
			if (dis[nxt] <= dis[cur] + nc) continue;
			dis[nxt] = dis[cur] + nc;
			pq.push({ dis[nxt], nxt });
		}
	}

	return dis[en] != INF ? dis[en] : -1;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);

	cin >> n >> m;
	adj.assign(n + 1, vector<pii>());

	while (m--) {
		int u, v, w;
		cin >> u >> v >> w;
		adj[u].push_back({ w, v });
	}

	int x, y, z;
	cin >> x >> y >> z;

	int xy = dijkstra(x, y), yz = dijkstra(y, z);
	cout << (xy != -1 && yz != -1 ? xy + yz : -1) << ' ';

	adj[y].clear();
	int xz = dijkstra(x, z);
	cout << xz << '\n';

	return 0;
}