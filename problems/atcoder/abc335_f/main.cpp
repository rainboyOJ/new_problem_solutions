/**
 * Author by Rainboy blog: https://rainboylv.com github: https://github.com/rainboylvx
 * rbook: -> https://rbook.roj.ac.cn  https://rbook2.roj.ac.cn
 * rainboy的学习导航网站: https://idx.roj.ac.cn
 * create_at: 2026-12-03 12:43
 * update_at: 2026-12-03 12:45
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200005;
const int MAXB = 455; // 满足 MAXB > floor(sqrt(200000)) = 447
const int MOD = 998244353;

int n, block;
int step[MAXN];             // step[i] 表示方格 i 上给出的跳跃步长 A_i
int dp[MAXN];               // dp[i] 表示棋子停在方格 i 的合法路径数（即最大黑格为 i 的集合数）
int bucket[MAXB][MAXB];     // bucket[x][r] 累加步长 x <= block 且起点下标模 x 余 r 的 dp 值

void add_mod(int &target, int val) {
    target += val;
    if (target >= MOD) target -= MOD;
}

void read_input() {
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> step[i];
    }
}

void solve() {
    block = static_cast<int>(sqrt(n));
    if (block < 1) block = 1;

    dp[1] = 1;
    int ans = 0;

    for (int i = 1; i <= n; i++) {
        // 先从所有小步长对应的余数桶中拉取贡献，保证只统计编号严格小于 i 的前驱。
        for (int x = 1; x <= block; x++) {
            add_mod(dp[i], bucket[x][i % x]);
        }
        add_mod(ans, dp[i]);

        // 计算完 dp[i] 后再向外转移，避免把自己算进自己的同余桶中。
        if (step[i] <= block) {
            add_mod(bucket[step[i]][i % step[i]], dp[i]);
        } else {
            // 步长大于阈值时，后继方格稀疏，直接向后刷表。
            for (int j = i + step[i]; j <= n; j += step[i]) {
                add_mod(dp[j], dp[i]);
            }
        }
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    read_input();
    solve();

    return 0;
}
