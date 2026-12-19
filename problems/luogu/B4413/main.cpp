/**
 * Author by Rainboy blog: https://rainboylv.com github: https://github.com/rainboylvx
 * rbook: -> https://rbook.roj.ac.cn  https://rbook2.roj.ac.cn
 * rainboy的学习导航网站: https://idx.roj.ac.cn
 * create_at: 2026-12-19 09:42
 * update_at: 2026-12-19 09:50
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 105;

int n;        // 数组长度
int a[MAXN];  // 待清零的整数数组（下标从 1 开始）

// 按题意直接模拟每次寻找最大值与最小非零值并相减的过程
void solve() {
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }

    int ops = 0; // 记录总操作次数
    while (true) {
        int max_val = 0;
        int max_idx = 1;
        // 找最大值；使用 >= 可在最大值相同时保留更大的下标
        for (int i = 1; i <= n; i++) {
            if (a[i] >= max_val) {
                max_val = a[i];
                max_idx = i;
            }
        }

        // 最大值为 0 说明数组已经全部清零
        if (max_val == 0) {
            break;
        }

        int min_val = max_val;
        // 找所有非零元素中的最小值
        for (int i = 1; i <= n; i++) {
            if (a[i] > 0 && a[i] < min_val) {
                min_val = a[i];
            }
        }

        a[max_idx] -= min_val;
        ops++;
    }

    cout << ops << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}
