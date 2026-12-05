/**
 * Author by Rainboy blog: https://rainboylv.com github: https://github.com/rainboylvx
 * rbook: -> https://rbook.roj.ac.cn  https://rbook2.roj.ac.cn
 * rainboy的学习导航网站: https://idx.roj.ac.cn
 * create_at: 2026-12-05 09:57
 * update_at: 2026-12-05 09:57
 */
/* P2440 木材加工 */
/* 闭区间 while (l <= r) + 随手记账法（模型 B：求满足条件的最大切割长度）。 */

#include <iostream>
using namespace std;

const int MAXN = 100005;

int n;
long long k;
long long wood[MAXN];

// 判断每段长度为 mid 时，能否切出至少 k 段
bool check(long long mid) {
    long long cnt = 0;
    for (int i = 1; i <= n; i++) {
        cnt += wood[i] / mid;
        if (cnt >= k) return true;
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> k;
    long long max_len = 0;
    for (int i = 1; i <= n; i++) {
        cin >> wood[i];
        if (wood[i] > max_len) max_len = wood[i];
    }

    // 在闭区间 [1, max_len] 上求最大合法长度（模型 B），无解时保持初值 0
    long long l = 1, r = max_len;
    long long ans = 0;
    while (l <= r) {
        long long mid = (l + r) / 2;
        if (check(mid)) {
            ans = mid;     // mid 可行，立即记账
            l = mid + 1;   // 贪心向右寻找更大的切割长度
        } else {
            r = mid - 1;   // 段数不足，向左缩短切割长度
        }
    }

    cout << ans << '\n';
    return 0;
}
