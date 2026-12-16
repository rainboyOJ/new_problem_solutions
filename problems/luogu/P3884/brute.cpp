/**
 * Author by Rainboy blog: https://rainboylv.com github: https://github.com/rainboylvx
 * rbook: -> https://rbook.roj.ac.cn  https://rbook2.roj.ac.cn
 * rainboy的学习导航网站: https://idx.roj.ac.cn
 * create_at: 2026-12-16 20:24
 * update_at: 2026-12-16 20:24
 */
// brute.cpp：小数据朴素对拍解，逐层上跳父亲求 LCA，仅用于验证与对拍。
#include <bits/stdc++.h>
using namespace std;

const int maxn = 105;

int n;
vector<int> g[maxn];
int parent_node[maxn]; // parent_node[u]：点 u 的父亲，根为 0
int dep[maxn];         // dep[u]：点 u 的深度，根为 1
int cnt[maxn];         // cnt[d]：深度为 d 的节点数量

void dfs(int u, int fa) {
    parent_node[u] = fa;
    dep[u] = dep[fa] + 1;
    cnt[dep[u]]++;
    for (int v : g[u]) {
        if (v == fa) {
            continue;
        }
        dfs(v, u);
    }
}

// 朴素一步步向上爬找最近公共祖先。
int lca_brute(int u, int v) {
    while (dep[u] > dep[v]) {
        u = parent_node[u];
    }
    while (dep[v] > dep[u]) {
        v = parent_node[v];
    }
    while (u != v) {
        u = parent_node[u];
        v = parent_node[v];
    }
    return u;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    int x, y;
    cin >> x >> y;

    dfs(1, 0);

    int max_depth = 0;
    int max_width = 0;
    for (int i = 1; i <= n; ++i) {
        if (dep[i] > max_depth) {
            max_depth = dep[i];
        }
        if (cnt[dep[i]] > max_width) {
            max_width = cnt[dep[i]];
        }
    }

    int w = lca_brute(x, y);
    int ans_dist = 2 * (dep[x] - dep[w]) + (dep[y] - dep[w]);

    cout << max_depth << '\n' << max_width << '\n' << ans_dist << '\n';
    return 0;
}
