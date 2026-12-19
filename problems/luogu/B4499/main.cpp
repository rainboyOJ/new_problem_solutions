/**
 * Author by Rainboy blog: https://rainboylv.com github: https://github.com/rainboylvx
 * rbook: -> https://rbook.roj.ac.cn  https://rbook2.roj.ac.cn
 * rainboy的学习导航网站: https://idx.roj.ac.cn
 * create_at: 2026-12-19 09:42
 * update_at: 2026-12-19 09:50
 */
#include <bits/stdc++.h>
using namespace std;

int n; // 枚举上界

// 判断正整数 x 的不含前导零二进制表示是否为回文串
bool is_binary_palindrome(int x) {
    int bits[35]; // 依次保存 x 从低位到高位的二进制数字
    int len = 0;  // 二进制位数

    while (x > 0) {
        bits[len] = x % 2;
        len++;
        x /= 2;
    }

    // 用左右两个下标向中间检查是否对称相等
    for (int left = 0, right = len - 1; left < right; left++, right--) {
        if (bits[left] != bits[right]) {
            return false;
        }
    }
    return true;
}

void solve() {
    cin >> n;
    int ans = 0; // 1 到 n 中二进制回文数的个数
    for (int i = 1; i <= n; i++) {
        if (is_binary_palindrome(i)) {
            ans++;
        }
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}
