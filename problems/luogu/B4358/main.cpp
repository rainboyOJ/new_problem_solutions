/**
 * Author by Rainboy blog: https://rainboylv.com github: https://github.com/rainboylvx
 * rbook: -> https://rbook.roj.ac.cn  https://rbook2.roj.ac.cn
 * rainboy的学习导航网站: https://idx.roj.ac.cn
 * create_at: 2026-12-19 09:42
 * update_at: 2026-12-19 09:50
 */
#include <bits/stdc++.h>
using namespace std;

int n; // 传输的数据个数

// 统计整数 x 的二进制表示中 1 的个数
int count_ones(int x) {
    int cnt = 0;
    while (x > 0) {
        if (x % 2 == 1) {
            cnt++;
        }
        x /= 2;
    }
    return cnt;
}

void solve() {
    cin >> n;
    int total_ones = 0; // 所有整数二进制中 1 的总个数
    for (int i = 1; i <= n; i++) {
        int val;
        cin >> val;
        total_ones += count_ones(val);
    }

    // 奇数个 1 校验码为 1，偶数个 1 校验码为 0
    int parity = total_ones % 2;
    cout << total_ones << ' ' << parity << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}
