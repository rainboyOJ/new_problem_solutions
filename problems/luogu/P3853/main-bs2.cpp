/**
 * Author by Rainboy blog: https://rainboylv.com github: https://github.com/rainboylvx
 * rbook: -> https://rbook.roj.ac.cn  https://rbook2.roj.ac.cn
 * rainboy的学习导航网站: https://idx.roj.ac.cn
 * create_at: 2026-12-05 09:57
 * update_at: 2026-12-05 09:57
 */
/* P3853 [TJOI2007] 路标设置 */
/* 闭区间 while (l <= r) + 随手记账法（模型 A：求最小的最大空旷指数）。 */

#include <iostream>
using namespace std;

const int MAXN = 100005;

int length, n, limit;
int pos[MAXN];
int gap[MAXN];

// 判断最大间距设为 mid 时，需要新增的路标数是否 <= limit
bool check(int mid) {
    int need = 0;
    for (int i = 1; i < n; i++) {
        need += (gap[i] - 1) / mid;
        if (need > limit) return false;
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> length >> n >> limit;
    for (int i = 1; i <= n; i++) {
        cin >> pos[i];
    }

    int max_gap = 0;
    for (int i = 2; i <= n; i++) {
        gap[i - 1] = pos[i] - pos[i - 1];
        if (gap[i - 1] > max_gap) max_gap = gap[i - 1];
    }

    // 在真实闭区间 [1, max_gap] 上求最小可行最大间距（模型 A）
    int l = 1, r = max_gap;
    int ans = -1;
    while (l <= r) {
        int mid = (l + r) / 2;
        if (check(mid)) {
            ans = mid;     // mid 可行，立即记账
            r = mid - 1;   // 贪心向左寻找更小的最大间距
        } else {
            l = mid + 1;   // 需要新增的路标过多，向右放宽间距
        }
    }

    cout << ans << '\n';
    return 0;
}
