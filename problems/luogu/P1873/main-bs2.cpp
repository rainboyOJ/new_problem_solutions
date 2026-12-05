/**
 * Author by Rainboy blog: https://rainboylv.com github: https://github.com/rainboylvx
 * rbook: -> https://rbook.roj.ac.cn  https://rbook2.roj.ac.cn
 * rainboy的学习导航网站: https://idx.roj.ac.cn
 * create_at: 2026-12-05 09:57
 * update_at: 2026-12-05 09:57
 */
/* P1873 [COCI 2011/2012 #5] EKO / 砍树 */
/* 闭区间 while (l <= r) + 随手记账法（模型 B：求满足条件的最大值）。 */

#include <iostream>
using namespace std;

const int MAXN = 1000005;

int n;
long long need;    // 需要的木材总量
long long h[MAXN]; // 每棵树的高度

// 判断锯片高度设为 mid 时，得到的木材总量是否 >= need
bool check(long long mid) {
    long long sum = 0;
    for (int i = 1; i <= n; i++) {
        if (h[i] > mid) {
            sum += h[i] - mid;
            if (sum >= need) return true;
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> need;
    long long max_h = 0;
    for (int i = 1; i <= n; i++) {
        cin >> h[i];
        if (h[i] > max_h) max_h = h[i];
    }

    // 在真实闭区间 [0, max_h] 上求最大合法高度（模型 B）
    long long l = 0, r = max_h;
    long long ans = -1;
    while (l <= r) {
        long long mid = (l + r) / 2;
        if (check(mid)) {
            ans = mid;     // mid 可行，立即记账
            l = mid + 1;   // 贪心向右寻找更高的锯片位置
        } else {
            r = mid - 1;   // 木材不够，向左降低锯片高度
        }
    }

    cout << ans << '\n';
    return 0;
}
