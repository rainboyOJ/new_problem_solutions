/**
 * Author by Rainboy blog: https://rainboylv.com github: https://github.com/rainboylvx
 * rbook: -> https://rbook.roj.ac.cn  https://rbook2.roj.ac.cn
 * rainboy的学习导航网站: https://idx.roj.ac.cn
 * create_at: 2026-12-16 19:40
 * update_at: 2026-12-16 19:40
 */
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ull = unsigned long long;
using ui = unsigned int;

const int maxn = 5e5 + 5; // 题目 n <= 5e5，相比 2e6 可大幅减少倍增表内存占用
const int MAXLOG = 19;    // 满足 2^MAXLOG >= n（2^19 = 524288 >= 5e5）

int n, q;
ui s;
int root;
int lstans = 0;

vector<int> e[maxn];      // 无向树邻接表
int dep[maxn];            // dep[u]：点 u 的深度，根深度为 1，哨兵 dep[0] = 0
int up[maxn][MAXLOG + 1]; // up[u][j]：点 u 的 2^j 级祖先，哨兵 up[0][*] = 0
int lg;                   // 实际用到的最大指数 floor(log2(n))

inline ui get(ui x) {
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    return s = x;
}

void read_data() {
    cin >> n >> q >> s;
    for (int i = 1; i <= n; ++i) {
        int u;
        cin >> u;
        if (u == 0) {
            root = i;
            continue;
        }
        e[i].push_back(u);
        e[u].push_back(i);
    }
}

// 一次 DFS 同步算出深度 dep 与整张倍增表 up：进入 u 时所有祖先的 up 行已经填完。
void dfs_get_dep(int u, int fa, int d) {
    dep[u] = d;
    up[u][0] = fa;
    for (int j = 1; j <= lg; ++j) {
        up[u][j] = up[up[u][j - 1]][j - 1];
    }

    for (int v : e[u]) {
        if (v == fa) {
            continue;
        }
        dfs_get_dep(v, u, d + 1);
    }
}

// 求点 x 的 k 级祖先：按 k 的二进制位逐位上跳，越界时停在哨兵 0。
int get_k_fa(int x, int k) {
    for (int j = 0; j <= lg && x; ++j) {
        if ((k >> j) & 1) {
            x = up[x][j];
        }
    }
    return x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    read_data();

    lg = 0;
    while (lg < MAXLOG && (1 << (lg + 1)) <= n) {
        ++lg;
    }
    dfs_get_dep(root, 0, 1);

    // i * lstans 最大可达 5e6 * 5e5 = 2.5e12，必须用 64 位整数保存并先提升再相乘。
    ull ans = 0;
    for (int i = 1; i <= q; ++i) {
        int x = static_cast<int>(((get(s) ^ static_cast<ui>(lstans)) % static_cast<ui>(n)) + 1);
        int k = static_cast<int>((get(s) ^ static_cast<ui>(lstans)) % static_cast<ui>(dep[x]));

        lstans = get_k_fa(x, k);
        ans ^= static_cast<ull>(i) * static_cast<ull>(lstans);
    }
    cout << ans << '\n';

    return 0;
}
