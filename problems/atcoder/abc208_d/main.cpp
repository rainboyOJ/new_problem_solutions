/**
 * Author by Rainboy blog: https://rainboylv.com github: https://github.com/rainboylvx
 * rbook: -> https://rbook.roj.ac.cn  https://rbook2.roj.ac.cn
 * rainboy的学习导航网站: https://idx.roj.ac.cn
 * create_at: 2026-11-17 21:02
 * update_at: 2026-11-17 21:32
 */
#include <bits/stdc++.h>
using namespace std;

const int maxn = 405;
const long long INF = 1e18; // 足够大的无穷大，避免相加溢出

int n, m;
long long dist[maxn][maxn];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (!(cin >> n >> m)) return 0;

    // 初始化邻接矩阵
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            dist[i][j] = (i == j ? 0 : INF);
        }
    }

    // 读入有向边
    for (int i = 0; i < m; ++i) {
        int u, v;
        long long w;
        cin >> u >> v >> w;
        dist[u][v] = min(dist[u][v], w);
    }

    long long ans = 0;

    // Floyd-Warshall 核心逻辑：
    // 第 k 轮循环结束后，dist[i][j] 恰好表示中间点仅允许在 1..k 之间的最短路
    for (int k = 1; k <= n; ++k) {
        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= n; ++j) {
                if (dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                }
                // 仅统计起点与终点不同且可达的情况
                if (i != j && dist[i][j] < INF) {
                    ans += dist[i][j];
                }
            }
        }
    }

    cout << ans << '\n';
    return 0;
}
