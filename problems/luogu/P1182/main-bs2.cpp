/**
 * Author by Rainboy blog: https://rainboylv.com github: https://github.com/rainboylvx
 * rbook: -> https://rbook.roj.ac.cn  https://rbook2.roj.ac.cn
 * rainboy的学习导航网站: https://idx.roj.ac.cn
 * create_at: 2026-12-05 09:57
 * update_at: 2026-12-05 09:57
 */
/* P1182 数列分段 Section II */
/* 闭区间 while (l <= r) + 随手记账法（模型 A：求最小的最大段和）。 */

#include <iostream>
using namespace std;

const int MAXN = 100005;

int n, m;
long long a[MAXN];

// 判断每段和上限为 mid 时，最少划分的段数是否 <= m
bool check(long long mid) {
    int segments = 1;
    long long cur_sum = 0;

    for (int i = 1; i <= n; i++) {
        if (cur_sum + a[i] <= mid) {
            cur_sum += a[i];
        } else {
            segments++;
            cur_sum = a[i];
            if (segments > m) return false;
        }
    }

    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    long long max_a = 0, sum = 0;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        if (a[i] > max_a) max_a = a[i];
        sum += a[i];
    }

    // 在闭区间 [max_a, sum] 上求最小可行最大段和（模型 A）
    long long l = max_a, r = sum;
    long long ans = -1;
    while (l <= r) {
        long long mid = (l + r) / 2;
        if (check(mid)) {
            ans = mid;     // mid 可行，立即记账
            r = mid - 1;   // 贪心向左寻找更小的段和上限
        } else {
            l = mid + 1;   // 段数超出 m，向右放宽段和上限
        }
    }

    cout << ans << '\n';
    return 0;
}
