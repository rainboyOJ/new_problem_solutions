/**
 * Author by Rainboy blog: https://rainboylv.com github: https://github.com/rainboylvx
 * rbook: -> https://rbook.roj.ac.cn  https://rbook2.roj.ac.cn
 * rainboy的学习导航网站: https://idx.roj.ac.cn
 * create_at: 2026-12-05 09:57
 * update_at: 2026-12-05 10:43
 */
/* P1678 烦恼的高考志愿 */
/* 闭区间 while (l <= r) + 随手记账法，只找第一个 >= score 的位置，再比较前一个位置。 */

#include <algorithm>
#include <iostream>
using namespace std;

const int MAXM = 100005;

int m, n;
int a[MAXM]; // 各学校录取分数线

// 模型 A：在闭区间 [l, r] 上找第一个 >= score 的位置，未找到返回 -1
int bs_find_first_ge(int l, int r, int score) {
    int ans = -1;
    while (l <= r) {
        int mid = (l + r) / 2;
        if (a[mid] >= score) {
            ans = mid;     // 满足 >= score，立即记账
            r = mid - 1;   // 继续向左找更接近 score 的分数线
        } else {
            l = mid + 1;
        }
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> m >> n;
    for (int i = 1; i <= m; i++) {
        cin >> a[i];
    }

    sort(a + 1, a + m + 1);

    long long total_diff = 0;
    for (int i = 1; i <= n; i++) {
        int score;
        cin >> score;

        int pos = bs_find_first_ge(1, m, score);

        // 只用 pos 和 pos - 1 即可覆盖所有情况，无需第二次二分和虚拟哨兵
        if (pos == -1) {
            total_diff += (long long)score - a[m];
        } else if (pos == 1) {
            total_diff += (long long)a[1] - score;
        } else {
            long long diff_right = (long long)a[pos] - score;
            long long diff_left = (long long)score - a[pos - 1];
            total_diff += min(diff_right, diff_left);
        }
    }

    cout << total_diff << '\n';
    return 0;
}
