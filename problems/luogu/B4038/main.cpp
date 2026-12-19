/**
 * Author by Rainboy blog: https://rainboylv.com github: https://github.com/rainboylvx
 * rbook: -> https://rbook.roj.ac.cn  https://rbook2.roj.ac.cn
 * rainboy的学习导航网站: https://idx.roj.ac.cn
 * create_at: 2026-12-19 09:42
 * update_at: 2026-12-19 09:50
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 10005;

int n;       // 当前这组序列的长度
int a[MAXN]; // 存放序列元素（下标从 1 开始）

// 判断单组序列是否存在前缀和等于后缀和的分割位置
void solve_case() {
    cin >> n;
    long long total_sum = 0; // 整个序列的总和
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        total_sum += a[i];
    }

    long long left_sum = 0; // 前 i 个数字的和
    bool found = false;
    // 分割位置 i 必须满足 1 <= i < n，保证左右两边都至少有一个数
    for (int i = 1; i < n; i++) {
        left_sum += a[i];
        long long right_sum = total_sum - left_sum;
        if (left_sum == right_sum) {
            found = true;
            break;
        }
    }

    cout << (found ? "Yes" : "No") << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t; // 测试用例组数
    cin >> t;
    while (t--) {
        solve_case();
    }

    return 0;
}
