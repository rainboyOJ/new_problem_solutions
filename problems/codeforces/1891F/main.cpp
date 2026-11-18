/**
 * Codeforces 1891F - A Growing Tree
 * 
 * 思路一：离线建树 + 树上 DFS 回溯 + 时间轴树状数组
 * 
 * 核心逻辑：
 * 1. 最终树的形态在离线后是完全确定的，我们可以先建出静态树。
 * 2. 节点 u 最终的权值，来自于所有满足「操作时刻发生在 u 创建之后」且「作用在 u 自身或其祖先节点」的子树加操作。
 * 3. 树上 DFS 时，从根节点到当前节点 u 的调用栈路径，天然就是 u 的所有祖先！
 * 4. 我们用树状数组维护「时间轴」上的修改：
 *    - 进入节点 u 时，把挂在 u 上的所有修改 (time, x) 单点加入到树状数组位置 time 处；
 *    - 节点 u 的答案即为树状数组在时间区间 [create_time[u] + 1, q] 的和；
 *    - 递归子节点；
 *    - 离开 u 时，回溯撤销挂在 u 上的修改，保证不影响兄弟子树。
 */

#include <iostream>
#include <vector>

using namespace std;

// 题目给出数据范围 q <= 5 * 10^5，总节点数 n <= q + 1
// 权值最大可达 5e5 * 10^9，累加会超出 32 位整型，必须用 long long
typedef long long ll;

const int MAXN = 500005;

// 操作结构体
struct Query {
    int type; // 1 表示添加子节点，2 表示子树加值
    int v;
    int x;
};

// 挂在节点上的修改操作
struct Operation {
    int time; // 操作发生的时刻 (1-based)
    ll x;     // 增加的数值
};

// 树状数组：维护时间轴上的点权增量，单点修改，区间查询
struct Fenwick {
    int n;
    vector<ll> tree;

    void init(int size) {
        n = size;
        tree.assign(n + 1, 0);
    }

    void add(int i, ll val) {
        for (; i <= n; i += i & -i) {
            tree[i] += val;
        }
    }

    ll query(int i) {
        ll sum = 0;
        for (; i > 0; i -= i & -i) {
            sum += tree[i];
        }
        return sum;
    }

    // 查询时间区间 [l, r] 内的增量和
    ll query_range(int l, int r) {
        if (l > r) return 0;
        return query(r) - query(l - 1);
    }
} bit;

int q;                       // 查询次数
int node_count;              // 树中当前节点总数
vector<int> adj[MAXN];       // 最终整棵树的邻接表（父节点 -> 子节点）
vector<Operation> ops[MAXN]; // 挂在每个节点上的类型 2 操作列表
int create_time[MAXN];       // 记录每个节点被创建的操作时刻（根节点为 0）
ll ans[MAXN];                // 记录每个节点的最终答案

void dfs(int u) {
    // 1. 进入节点 u：将作用在 u 上的修改操作加入时间轴树状数组
    for (const auto& op : ops[u]) {
        bit.add(op.time, op.x);
    }

    // 2. 统计节点 u 的权值：
    // 只有在 u 创建之后（即时刻 > create_time[u]）生效的祖先修改才算入 u 的权值
    ans[u] = bit.query_range(create_time[u] + 1, q);

    // 3. 递归遍历子节点
    for (int v : adj[u]) {
        dfs(v);
    }

    // 4. 离开节点 u 时回溯：撤销 u 上的操作，恢复树状数组状态
    for (const auto& op : ops[u]) {
        bit.add(op.time, -op.x);
    }
}

void solve() {
    cin >> q;

    // 初始化：初始只有根节点 1，创建时间为 0
    node_count = 1;
    adj[1].clear();
    ops[1].clear();
    create_time[1] = 0;

    // 离线读取所有操作并构建静态树结构
    for (int i = 1; i <= q; i++) {
        int type;
        cin >> type;
        if (type == 1) {
            int v;
            cin >> v;
            node_count++;
            int u = node_count;

            // 清空新节点的邻接表和操作列表
            adj[u].clear();
            ops[u].clear();

            // 记录边 v -> u 以及 u 的创建时间
            adj[v].push_back(u);
            create_time[u] = i;
        } else {
            int v, x;
            cin >> v >> x;
            // 将类型 2 操作按发生时间挂在节点 v 上
            ops[v].push_back({i, x});
        }
    }

    // 初始化时间轴大小为 q 的树状数组
    bit.init(q);

    // 从根节点 1 开始遍历整棵树
    dfs(1);

    // 按节点编号 1 到 node_count 输出最终数值
    for (int i = 1; i <= node_count; i++) {
        cout << ans[i] << (i == node_count ? "" : " ");
    }
    cout << "\n";
}

int main() {
    // 优化标准输入输出速度
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (cin >> t) {
        while (t--) {
            solve();
        }
    }
    return 0;
}
