/**
 * Author by Rainboy blog: https://rainboylv.com github: https://github.com/rainboylvx
 * rbook: -> https://rbook.roj.ac.cn  https://rbook2.roj.ac.cn
 * rainboy的学习导航网站: https://idx.roj.ac.cn
 * create_at: 2026-12-05 09:57
 * update_at: 2026-12-05 09:57
 */
/* P1824 [USACO05FEB] 进击的奶牛 Aggressive Cows G */
/* 闭区间 while (l <= r) + 随手记账法（模型 B：求最大的最近两头牛距离）。 */

#include <algorithm>
#include <iostream>
using namespace std;

const int MAXN = 100005;

int n, m;
int x[MAXN];

// 判断最近距离设为 dist 时，能否放下至少 m 头牛
bool check(int dist) {
    int cnt = 1;
    int last = x[1];

    for (int i = 2; i <= n; i++) {
        if (x[i] - last >= dist) {
            cnt++;
            last = x[i];
            if (cnt >= m) return true;
        }
    }

    return cnt >= m;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        cin >> x[i];
    }

    sort(x + 1, x + n + 1);

    // 在闭区间 [0, x[n] - x[1]] 上求最大可行间距（模型 B）
    int l = 0, r = x[n] - x[1];
    int ans = 0;
    while (l <= r) {
        int mid = (l + r) / 2;
        if (check(mid)) {
            ans = mid;     // mid 可行，立即记账
            l = mid + 1;   // 贪心向右寻找更大的最近距离
        } else {
            r = mid - 1;   // 放不下 m 头牛，向左缩小间距
        }
    }

    cout << ans << '\n';
    return 0;
}
