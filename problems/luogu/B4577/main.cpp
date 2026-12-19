/**
 * Author by Rainboy blog: https://rainboylv.com github: https://github.com/rainboylvx
 * rbook: -> https://rbook.roj.ac.cn  https://rbook2.roj.ac.cn
 * rainboy的学习导航网站: https://idx.roj.ac.cn
 * create_at: 2026-12-19 09:42
 * update_at: 2026-12-19 09:50
 */
#include <bits/stdc++.h>
using namespace std;

int n; // 整数个数

// 先求所有数的按位与，再统计结果中二进制 1 的个数
void solve() {
    cin >> n;

    int all_and = 0; // 保存所有输入整数按位与的结果
    cin >> all_and;
    for (int i = 2; i <= n; i++) {
        int val;
        cin >> val;
        // 只有所有数该位都为 1 时，按位与结果的对应位才是 1
        all_and = all_and & val;
    }

    int ans = 0; // 公共为 1 的二进制位数量
    while (all_and > 0) {
        if (all_and % 2 == 1) {
            ans++;
        }
        all_and /= 2;
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}
