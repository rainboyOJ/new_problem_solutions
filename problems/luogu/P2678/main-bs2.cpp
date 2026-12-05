/**
 * Author by Rainboy blog: https://rainboylv.com github: https://github.com/rainboylvx
 * rbook: -> https://rbook.roj.ac.cn  https://rbook2.roj.ac.cn
 * rainboy的学习导航网站: https://idx.roj.ac.cn
 * create_at: 2026-12-05 09:57
 * update_at: 2026-12-05 09:57
 */
/* P2678 [NOIP 2015 提高组] 跳石头 */
/* 闭区间 while (l <= r) + 随手记账法（模型 B：求最大的最短跳跃距离）。 */

#include <algorithm>
#include <iostream>
using namespace std;

const int MAXN = 50005;

long long L;
int N, M;
long long stone[MAXN];

// 判断最短跳跃距离设为 mid 时，需要移走的石头数是否 <= M
bool check(long long mid) {
    long long removed = 0;
    long long last = 0;

    for (int i = 1; i <= N + 1; i++) {
        if (stone[i] - last < mid) {
            removed++;
            if (removed > M) return false;
        } else {
            last = stone[i];
        }
    }

    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> L >> N >> M;
    for (int i = 1; i <= N; i++) {
        cin >> stone[i];
    }
    sort(stone + 1, stone + N + 1);
    stone[N + 1] = L;

    // 在真实闭区间 [0, L] 上求最大可行距离（模型 B）
    long long l = 0, r = L;
    long long ans = 0;
    while (l <= r) {
        long long mid = (l + r) / 2;
        if (check(mid)) {
            ans = mid;     // mid 可行，立即记账
            l = mid + 1;   // 贪心向右寻找更大的最短跳跃距离
        } else {
            r = mid - 1;   // 移走的石头过多，向左缩小距离
        }
    }

    cout << ans << '\n';
    return 0;
}
