#include <bits/stdc++.h>
using namespace std;

// 初始本金 s <= 10^6，每年利息最多为投资额的 10%，最多投资 40 年。
// 40 年后总资产不超过 10^6 * 1.1^40 ≈ 4.53 * 10^7，除以 1000 不超过 45300。
const int MAXD = 15;
const int MAXC = 50005;

long long s;        // 当前总资产
int n, d;           // 投资年数 n，债券种类数 d
int cost[MAXD];     // cost[i]：第 i 种债券的投资额（以 1000 元为单位）
int profit[MAXD];   // profit[i]：第 i 种债券每年的利息
long long dp[MAXC]; // dp[j]：预算为 j 个 1000 元时，一年内能获得的最大利息

void read_input() {
    cin >> s >> n >> d;
    for (int i = 1; i <= d; i++) {
        int a, b;
        cin >> a >> b;
        // 题目保证投资额 a 是 1000 的倍数，除以 1000 缩小背包容量。
        cost[i] = a / 1000;
        profit[i] = b;
    }
}

// 计算当前可用预算为 cap 个 1000 元时，这一年能获得的最大利息。
long long calc_year_profit(int cap) {
    // 每年重新规划投资组合，只需清空本次用到的 0..cap 范围。
    for (int j = 0; j <= cap; j++) {
        dp[j] = 0;
    }

    for (int i = 1; i <= d; i++) {
        // 每种债券可以购买多份，属于完全背包，容量必须正序枚举。
        for (int j = cost[i]; j <= cap; j++) {
            dp[j] = max(dp[j], dp[j - cost[i]] + profit[i]);
        }
    }

    return dp[cap];
}

void solve() {
    // 一年一年滚动投资：用当前总资产买债券，年底把利息并入总资产。
    for (int year = 1; year <= n; year++) {
        // 不足 1000 元的零头买不了任何债券，直接向下取整。
        int cap = (int)(s / 1000);
        s += calc_year_profit(cap);
    }

    cout << s << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    read_input();
    solve();

    return 0;
}
