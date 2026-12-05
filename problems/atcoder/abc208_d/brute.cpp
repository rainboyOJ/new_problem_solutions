#include <bits/stdc++.h>
using namespace std;

const long long INF = 1e18;

struct Edge {
    int to;
    long long w;
};

int n, m;
vector<Edge> g[50];
long long d[50];

// 计算特定 s, k 下到所有 t 的最短路
long long solve_sk(int s, int k) {
    for (int i = 1; i <= n; ++i) d[i] = INF;
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;
    d[s] = 0;
    pq.push({0, s});

    while (!pq.empty()) {
        auto [dist_u, u] = pq.top();
        pq.pop();
        if (dist_u > d[u]) continue;

        // 如果 u 不是起点且 u > k，则不能经过 u 中转
        if (u != s && u > k) continue;

        for (auto &e : g[u]) {
            int v = e.to;
            if (d[u] + e.w < d[v]) {
                d[v] = d[u] + e.w;
                pq.push({d[v], v});
            }
        }
    }

    long long sum = 0;
    for (int t = 1; t <= n; ++t) {
        if (s != t && d[t] < INF) {
            sum += d[t];
        }
    }
    return sum;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (!(cin >> n >> m)) return 0;
    for (int i = 0; i < m; ++i) {
        int u, v;
        long long w;
        cin >> u >> v >> w;
        g[u].push_back({v, w});
    }

    long long ans = 0;
    for (int k = 1; k <= n; ++k) {
        for (int s = 1; s <= n; ++s) {
            ans += solve_sk(s, k);
        }
    }

    cout << ans << '\n';
    return 0;
}
