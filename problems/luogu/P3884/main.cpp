/**
 * Author by Rainboy blog: https://rainboylv.com github: https://github.com/rainboylvx
 * rbook: -> https://rbook.roj.ac.cn  https://rbook2.roj.ac.cn
 * rainboy的学习导航网站: https://idx.roj.ac.cn
 * create_at: 2026-12-16 20:24
 * update_at: 2026-12-16 20:27
 */
#include <bits/stdc++.h>
using namespace std;

// 倍增（爬树）法求 LCA 与树上距离：沿用标准倍增 LCA 模板（裁剪掉不用的 kth_ancestor）。
// 编号 1..n；根为 1，根的父亲是哨兵 0，dep[0] = 0，up[0][*] 恒为 0。

const int maxn = 105;  // 本题 n <= 100
const int MAXLOG = 7;  // 满足 2^MAXLOG >= n（2^7 = 128 >= 100）

vector<int> g[maxn];
int dep[maxn];            // dep[u]：点 u 的深度，根为 1
int up[maxn][MAXLOG + 1]; // up[u][j]：点 u 的 2^j 级祖先
int cnt[maxn];            // cnt[d]：深度为 d 的节点个数，用于求树宽
int lg;                   // 实际用到的最大指数 floor(log2(n))

void add_edge(int u, int v) {
    g[u].push_back(v);
    g[v].push_back(u);
}

// 一次 DFS 算出深度 dep 与整张倍增表 up：进入 u 时所有祖先的 up 行已经就绪。
void dfs(int u, int fa) {
    dep[u] = dep[fa] + 1;
    up[u][0] = fa;
    for (int j = 1; j <= lg; ++j) {
        up[u][j] = up[up[u][j - 1]][j - 1];
    }
    for (int v : g[u]) {
        if (v == fa) {
            continue;
        }
        dfs(v, u);
    }
}

// 预处理入口：算出 lg 并从根开始一次 DFS。
void build(int n, int root) {
    lg = 0;
    while (lg < MAXLOG && (1 << (lg + 1)) <= n) {
        ++lg;
    }
    dfs(root, 0);
}

int lca(int u, int v) {
    if (dep[u] < dep[v]) {
        swap(u, v);
    }
    // 第一步：先将较深的 u 提到与 v 同一深度（dep[0] = 0 会自然拦住越界跳）。
    for (int j = lg; j >= 0; --j) {
        if (dep[up[u][j]] >= dep[v]) {
            u = up[u][j];
        }
    }
    if (u == v) {
        return u;
    }
    // 第二步：从大步到小步一起上跳，停在 LCA 的两个不同儿子上。
    for (int j = lg; j >= 0; --j) {
        if (up[u][j] != up[v][j]) {
            u = up[u][j];
            v = up[v][j];
        }
    }
    return up[u][0];
}

// 树上两点间的无向边数：dist(u, v) = dep[u] + dep[v] - 2 * dep[lca(u, v)]。
int dist(int u, int v) {
    int w = lca(u, v);
    return dep[u] + dep[v] - 2 * dep[w];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        add_edge(u, v);
    }
    int x, y;
    cin >> x >> y;

    build(n, 1);

    // 统计最大深度与最大层宽。
    int max_depth = 0;
    int max_width = 0;
    for (int i = 1; i <= n; ++i) {
        cnt[dep[i]]++;
        if (dep[i] > max_depth) {
            max_depth = dep[i];
        }
        if (cnt[dep[i]] > max_width) {
            max_width = cnt[dep[i]];
        }
    }

    // 路径 x -> y 在 w = lca(x, y) 处折返：
    // dist(x, y) 是总边数（向上边数 + 向下边数），dist(x, w) 是向根边数，
    // 相加即为 2 * 向根边数 + 向叶边数。
    int w = lca(x, y);
    int ans_dist = dist(x, y) + dist(x, w);

    cout << max_depth << '\n' << max_width << '\n' << ans_dist << '\n';
    return 0;
}
