/**
 * Author by Rainboy blog: https://rainboylv.com github: https://github.com/rainboylvx
 * rbook: -> https://rbook.roj.ac.cn  https://rbook2.roj.ac.cn
 * rainboy的学习导航网站: https://idx.roj.ac.cn
 * create_at: 2026-12-05 09:57
 * update_at: 2026-12-05 09:57
 */
/* P1102 A-B 数对 */
/* 排序后使用闭区间随手记账法：模型 A 找下界，模型 B 找上界，统计 B = A - C 的出现次数。 */

#include <algorithm>
#include <iostream>
using namespace std;

const int MAXN = 200005;

int n;
long long c;
long long a[MAXN];

// 模型 A：在闭区间 [l, r] 上寻找第一个 >= val 的位置，未找到返回 -1
int bs_find_first_ge(int l, int r, long long val) {
    int ans = -1;

    while (l <= r) {
        int mid = (l + r) / 2;
        if (a[mid] >= val) {
            ans = mid;     // 满足条件，立即记账
            r = mid - 1;   // 继续向左寻找更靠前的位置
        } else {
            l = mid + 1;
        }
    }

    return ans;
}

// 模型 B：在闭区间 [l, r] 上寻找最后一个 <= val 的位置，未找到返回 -1
int bs_find_last_le(int l, int r, long long val) {
    int ans = -1;

    while (l <= r) {
        int mid = (l + r) / 2;
        if (a[mid] <= val) {
            ans = mid;     // 满足条件，立即记账
            l = mid + 1;   // 继续向右寻找更靠后的位置
        } else {
            r = mid - 1;
        }
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> c;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }

    sort(a + 1, a + n + 1);

    long long ans = 0;
    for (int i = 1; i <= n; i++) {
        long long target = a[i] - c;
        int left_pos = bs_find_first_ge(1, n, target);
        int right_pos = bs_find_last_le(1, n, target);
        // 只有上下界都存在且满足 left_pos <= right_pos 时，target 才真正出现过
        if (left_pos != -1 && right_pos != -1 && left_pos <= right_pos) {
            ans += right_pos - left_pos + 1;
        }
    }

    cout << ans << '\n';
    return 0;
}
