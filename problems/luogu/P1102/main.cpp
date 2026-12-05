/**
 * P1102 A-B 数对
 * 算法：排序 + 二分查找
 * 思想：将 A - B = C 变形为 B = A - C。
 * 数组排序后，对于每个 A，等于 B 的元素个数即为：
 * 第一个 >= (B + 1) 的位置 减去 第一个 >= B 的位置。
 */

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200005;

int n;
long long c;
long long a[MAXN];

// 查找第一个 >= x 的位置（等价于 lower_bound）
// 若所有数都 < x，则返回 n + 1 作为右边界哨兵
int find_ge(long long x) {
    int pos = n + 1;
    int l = 1, r = n;
    while (l <= r) {
        int mid = (l + r) / 2;
        if (a[mid] >= x) {
            pos = mid;
            r = mid - 1; // 往左继续找首个出现位置
        } else {
            l = mid + 1;
        }
    }
    return pos;
}

int main() {
    // 优化输入输出
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> c;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }

    // 升序排序，满足单调性以便二分
    sort(a + 1, a + n + 1);

    long long ans = 0;
    // 枚举 A = a[i]，统计等于 B = a[i] - c 的元素个数
    for (int i = 1; i <= n; i++) {
        long long B = a[i] - c;
        // 等于 B 的元素个数 = 第一个 >= (B + 1) 的下标 - 第一个 >= B 的下标
        ans += find_ge(B + 1) - find_ge(B);
    }

    cout << ans << "\n";
    return 0;
}
