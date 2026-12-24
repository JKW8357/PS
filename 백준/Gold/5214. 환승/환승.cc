#include <bits/stdc++.h>
using namespace std;
using pii = pair<int, int>;

int n, k, m;
const int INF = (int)1e9;
vector<vector<pii>> adj;
vector<int> dis;

int dijkstra(int st, int en) {
	priority_queue<pii, vector<pii>, greater<pii>> pq;
	dis.assign(n + m + 1, INF);
	dis[st] = 1;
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

	cin >> n >> k >> m;
	adj.assign(n + m + 1, vector<pii>());

	for (int v = n + 1; v <= n + m; v++) {
		for (int j = 0; j < k; j++) {
			int u; cin >> u;
			adj[u].push_back({ 0, v });
			adj[v].push_back({ 1, u });
		}
	}

	cout << dijkstra(1, n) << '\n';
	return 0;
}