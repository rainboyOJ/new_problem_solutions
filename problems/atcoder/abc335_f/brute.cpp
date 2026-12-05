/**
 * Author by Rainboy blog: https://rainboylv.com github: https://github.com/rainboylvx
 * rbook: -> https://rbook.roj.ac.cn  https://rbook2.roj.ac.cn
 * rainboy的学习导航网站: https://idx.roj.ac.cn
 * create_at: 2026-12-03 12:43
 * update_at: 2026-12-03 12:45
 */
// brute.cpp：小数据暴力解，用来帮助理解题意并辅助对拍。
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200005;
const int MOD = 998244353;

int n;
int step[MAXN]; // step[i] 表示方格 i 上给出的跳跃步长 A_i
int dp[MAXN];   // dp[i] 表示棋子停在方格 i 的方案数，等价于最大黑格为 i 的集合数

void read_input() {
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> step[i];
    }
}

void solve() {
    // 方格 1 初始为黑色，只能从方格 1 出发。
    dp[1] = 1;
    int ans = 0;

    for (int i = 1; i <= n; i++) {
        ans += dp[i];
        if (ans >= MOD) ans -= MOD;

        // 朴素刷表：枚举从方格 i 出发跳出的所有步数 x >= 1。
        for (int j = i + step[i]; j <= n; j += step[i]) {
            dp[j] += dp[i];
            if (dp[j] >= MOD) dp[j] -= MOD;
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
