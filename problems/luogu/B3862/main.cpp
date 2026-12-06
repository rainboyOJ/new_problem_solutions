/**
 * Author by Rainboy blog: https://rainboylv.com github: https://github.com/rainboylvx
 * rbook: -> https://rbook.roj.ac.cn  https://rbook2.roj.ac.cn
 * rainboy的学习导航网站: https://idx.roj.ac.cn
 */
#include <iostream>
#include <vector>
using namespace std;

const int maxn = 1e5 + 5;
int n, m;
vector<int> g[maxn];
int ans[maxn];

void dfs(int u, int max_id) {
    ans[u] = max_id;
    for (auto v : g[u]) {
        if (!ans[v]) {
            dfs(v, max_id);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        // 反向建边：若原图中 u 能到 v，则反向图中 v 能到 u
        g[v].push_back(u);
    }

    // 从大到小遍历每个点作为最大值发起 DFS
    for (int i = n; i >= 1; --i) {
        if (!ans[i]) {
            dfs(i, i);
        }
    }

    for (int i = 1; i <= n; ++i) {
        cout << ans[i] << " ";
    }
    cout << "\n";

    return 0;
}
