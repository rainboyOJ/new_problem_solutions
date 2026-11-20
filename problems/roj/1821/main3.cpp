// main3.cpp：线性 DP（0/1 状态机记录是否已经选过至少一个 B）
#include <algorithm>
#include <iostream>

using namespace std;

const int MAXN = 100000 + 5;
const long long INF = 4e18;

// dp[i][0]：前 i 个位置一个 B 都没选（全选 A）的最小花费
// dp[i][1]：前 i 个位置已经至少选了一个 B 的最小花费
long long dp[MAXN][2];

// 使用 0/1 状态机 DP 求解至少选一个 B 的最小总花费
long long solve() {
    int n;
    cin >> n;

    dp[0][0] = 0;
    dp[0][1] = INF; // 前 0 个位置不可能已经选过 B，设为无穷大防止非法转移

    for (int i = 1; i <= n; i++) {
        long long a, b;
        cin >> a >> b;

        // 维持未选 B 的状态，第 i 个位置只能选 A
        dp[i][0] = dp[i - 1][0] + a;

        // 达到至少选一个 B 的状态：
        // 1) 前面已经选过 B，第 i 个位置可任选 A 或 B
        // 2) 前面全选 A，第 i 个位置必须选 B
        dp[i][1] = min(dp[i - 1][1] + min(a, b), dp[i - 1][0] + b);
    }

    return dp[n][1];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << solve() << "\n";
    return 0;
}
