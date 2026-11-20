// main.cpp：贪心（先忽略限制各自取最优，若全选 A 则挑改选代价最小的位置改选 B）
#include <algorithm>
#include <iostream>

using namespace std;

const long long INF = 4e18;

// 读入数据并用贪心求解至少选一个 B 的最小总花费
long long solve() {
    int n;
    cin >> n;

    long long base_sum = 0;       // 无约束时每个位置选 min(a, b) 的总花费
    bool has_b = false;           // 是否已有位置选 B（即存在 b <= a）
    long long min_extra = INF;    // 把一个原本选 A 的位置改选为 B 的最小额外代价

    for (int i = 1; i <= n; i++) {
        long long a, b;
        cin >> a >> b;
        if (b <= a) {
            // b <= a 时选 B 不亏，无约束最优解已经合法
            base_sum += b;
            has_b = true;
        } else {
            base_sum += a;
            // 若最终全选了 A，必须挑一个改选代价 b - a 最小的位置反悔
            min_extra = min(min_extra, b - a);
        }
    }

    if (has_b) {
        return base_sum;
    }
    return base_sum + min_extra;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << solve() << "\n";
    return 0;
}
