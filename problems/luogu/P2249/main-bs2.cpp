/**
 * Author by Rainboy blog: https://rainboylv.com github: https://github.com/rainboylvx
 * rbook: -> https://rbook.roj.ac.cn  https://rbook2.roj.ac.cn
 * rainboy的学习导航网站: https://idx.roj.ac.cn
 * create_at: 2026-12-05 09:57
 * update_at: 2026-12-05 09:57
 */
/* P2249 【深基13.例1】查找 */
/* 使用闭区间 while (l <= r) + 随手记账法，寻找第一个 >= x 的位置。 */

#include <iostream>
using namespace std;

const int MAXN = 1000005;

int n, m;
int a[MAXN]; // 单调不减数组

// 模型 A：在闭区间 [l, r] 上寻找第一个 >= val 的位置，未找到返回 -1
int bs_find_first_ge(int l, int r, int val) {
    int ans = -1; // 记账变量：初始为 -1 表示尚未找到合法位置

    while (l <= r) {
        int mid = (l + r) / 2;
        if (a[mid] >= val) {
            ans = mid;     // mid 满足要求，立即记账
            r = mid - 1;   // 贪心向左缩小范围，寻找更靠前的解
        } else {
            l = mid + 1;   // mid 及左侧均过小，向右半区间搜索
        }
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }

    for (int i = 1; i <= m; i++) {
        int x;
        cin >> x;

        int pos = bs_find_first_ge(1, n, x);
        // 只有命中位置存在且值确实等于 x 时才输出编号，否则输出 -1
        if (pos != -1 && a[pos] == x) {
            cout << pos;
        } else {
            cout << -1;
        }
        if (i == m) {
            cout << '\n';
        } else {
            cout << ' ';
        }
    }

    return 0;
}
