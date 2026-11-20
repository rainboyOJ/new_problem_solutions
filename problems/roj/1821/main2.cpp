// main2.cpp：枚举强制选 B 的位置，利用全局无约束最优和去重优化至 O(n)
#include <algorithm>
#include <iostream>

using namespace std;

const int MAXN = 100000 + 5;
const long long INF = 4e18;

long long cost_a[MAXN]; // cost_a[i] 表示第 i 个位置选方案 A 的花费
long long cost_b[MAXN]; // cost_b[i] 表示第 i 个位置选方案 B 的花费

// 枚举必选 B 的位置并结合预处理总和求解
long long solve() {
    int n;
    cin >> n;

    long long base_sum = 0; // 所有位置无约束时各取 min(a_i, b_i) 的总和
    for (int i = 1; i <= n; i++) {
        cin >> cost_a[i] >> cost_b[i];
        base_sum += min(cost_a[i], cost_b[i]);
    }

    long long ans = INF;
    // 枚举强制第 i 个位置选方案 B，其余位置仍按无约束最优取 min
    for (int i = 1; i <= n; i++) {
        long long cur = base_sum - min(cost_a[i], cost_b[i]) + cost_b[i];
        ans = min(ans, cur);
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << solve() << "\n";
    return 0;
}
