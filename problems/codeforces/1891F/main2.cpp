/**
 * Codeforces 1891F - A Growing Tree
 * 
 * 思路二：离线建树 + DFS 序差分 + 时间轴正向扫描（偏移量抵消法）
 * 
 * 核心逻辑：
 * 1. 离线读入所有操作，先构建出最终形态的整棵静态树。
 * 2. 对最终树进行 DFS，求出每个节点的 DFS 序时间戳 in[u] 和 out[u]。
 *    这样以 u 为根的子树，在 DFS 序上对应一段连续闭区间 [in[u], out[u]]。
 * 3. 我们按操作发生的先后顺序（1 到 q）模拟整个过程，使用树状数组维护 DFS 序上的差分数组：
 *    - 类型 2 操作：对子树 v 加 x，相当于在差分数组上进行区间加，即 in[v] 处 +x，out[v] + 1 处 -x。
 *    - 类型 1 操作：创建新节点 u。此时由于 u 刚加入，初值必须为 0；
 *      但此时祖先在之前已经进行过的子树加操作，已经累加到了位置 in[u] 上。
 *      我们查询当前位置 in[u] 的前缀和，记为 offset[u]（即 u 被创建时已经“白嫖”到的历史增量）。
 * 4. 所有操作处理完后，每个点 u 最终的累计值为 final_val[u] = query(in[u])。
 *    其真正应得的数值即为：ans[u] = final_val[u] - offset[u]（根节点 1 的 offset 为 0）。
 */

#include <iostream>
#include <vector>

using namespace std;

// 题目给出数据范围 q <= 5 * 10^5，总节点数 n <= q + 1
// 权值累加会超出 32 位整型，必须用 long long
typedef long long ll;

const int MAXN = 500005;

// 保存每个操作的原始输入信息
struct Query {
    int type; // 1 表示添加新节点，2 表示子树加值
    int v;
    int x;
    int u;    // 若为类型 1 操作，记录新创建的节点编号
};

// 树状数组：维护 DFS 序上的差分数组，支持单点加、前缀和查询（即区间加、单点查）
struct Fenwick {
    int n;
    vector<ll> tree;

    void init(int size) {
        n = size;
        tree.assign(n + 2, 0); // 注意差分会修改 out[v] + 1，数组多开一位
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

    // 在 DFS 序区间 [l, r] 上统一加上 val
    void range_add(int l, int r, ll val) {
        add(l, val);
        add(r + 1, -val);
    }
} bit;

int q;                   // 查询次数
int node_count;          // 树中的节点总数
vector<int> adj[MAXN];   // 最终静态树的邻接表（父节点 -> 子节点）
int in_time[MAXN];       // 节点进入 DFS 序的时间戳
int out_time[MAXN];      // 节点离开 DFS 序的时间戳
int timer;               // DFS 时间戳计数器
ll offset_val[MAXN];     // 记录节点被创建时已经存在的前缀累加和
Query queries[MAXN];     // 存储所有查询

// DFS 求整棵树的 DFS 序，将子树映射到连续区间 [in_time[u], out_time[u]]
void dfs_order(int u) {
    in_time[u] = ++timer;
    for (int v : adj[u]) {
        dfs_order(v);
    }
    out_time[u] = timer;
}

void solve() {
    cin >> q;

    // 初始化：开始只有根节点 1
    node_count = 1;
    adj[1].clear();
    offset_val[1] = 0; // 根节点从时刻 0 就存在，初始偏移量为 0

    // 1. 读入所有操作，离线构建静态树
    for (int i = 1; i <= q; i++) {
        cin >> queries[i].type;
        if (queries[i].type == 1) {
            cin >> queries[i].v;
            node_count++;
            int u = node_count;
            queries[i].u = u; // 记录创建的节点编号

            adj[u].clear();
            offset_val[u] = 0;
            adj[queries[i].v].push_back(u); // 建立父子边
        } else {
            cin >> queries[i].v >> queries[i].x;
        }
    }

    // 2. DFS 遍历求整棵树的 DFS 序
    timer = 0;
    dfs_order(1);

    // 3. 初始化树状数组，大小为整棵树的节点总数 node_count
    bit.init(node_count);

    // 4. 正向按时间顺序模拟每个操作
    for (int i = 1; i <= q; i++) {
        if (queries[i].type == 1) {
            int u = queries[i].u;
            // 新节点加入时，记录此时其所在位置的历史累计增量
            offset_val[u] = bit.query(in_time[u]);
        } else {
            int v = queries[i].v;
            ll x = queries[i].x;
            // 类型 2：为子树 v 的所有点加 x，对应 DFS 序闭区间 [in_time[v], out_time[v]]
            bit.range_add(in_time[v], out_time[v], x);
        }
    }

    // 5. 计算并输出最终结果：每个点的最终总增量减去创建前的初始偏移量
    for (int i = 1; i <= node_count; i++) {
        ll final_val = bit.query(in_time[i]);
        ll ans = final_val - offset_val[i];
        cout << ans << (i == node_count ? "" : " ");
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
