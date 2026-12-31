#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using pll = pair<ll, ll>;

ll n, m;
const ll INF = (ll)1e11;
vector<vector<pll>> adj;

vector<ll> dijkstra(ll st) {
	priority_queue<pll, vector<pll>, greater<pll>> pq;
	vector<ll> dis(n + 1, INF);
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

	return dis;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);

	cin >> n >> m;
	adj.assign(n + 1, vector<pll>());

	while (m--) {
		int u, v, w;
		cin >> u >> v >> w;
		adj[u].push_back({ w, v });
		adj[v].push_back({ w, u });
	}

	ll x, z, p;
	cin >> x >> z >> p;
	
	vector<ll> dx = dijkstra(x);
	vector<ll> dz = dijkstra(z);

	ll ans = LLONG_MAX;
	while (p--) {
		int y; cin >> y;
		if (y == x || y == z) continue;
		if (dx[y] == INF || dz[y] == INF) continue;
		ans = min(ans, dx[y] + dz[y]);
	}

	cout << (ans != LLONG_MAX ? ans : -1) << '\n';
	return 0;
}