/**
 * Author by Rainboy blog: https://rainboylv.com github: https://github.com/rainboylvx
 * rbook: -> https://rbook.roj.ac.cn  https://rbook2.roj.ac.cn
 * rainboy的学习导航网站: https://idx.roj.ac.cn
 * create_at: 2026-12-19 09:42
 * update_at: 2026-12-19 09:50
 */
#include <bits/stdc++.h>
using namespace std;

int n; // 连续记录的天数

// 边读入每日最高气温，边维护当前连续上升天数与历史最大值
void solve() {
    cin >> n;

    int prev_temp = 0; // 上一天的最高气温
    cin >> prev_temp;

    int cur_len = 1; // 以当前天结尾的连续上升天数
    int max_len = 1; // 迄今为止最长的连续上升天数

    for (int i = 2; i <= n; i++) {
        int cur_temp;
        cin >> cur_temp;
        if (cur_temp > prev_temp) {
            // 今天比昨天高，连续上升天数加 1
            cur_len++;
        } else {
            // 上升中断，从今天起重新记为 1 天
            cur_len = 1;
        }
        if (cur_len > max_len) {
            max_len = cur_len;
        }
        prev_temp = cur_temp;
    }

    cout << max_len << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}
