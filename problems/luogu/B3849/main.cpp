/**
 * Author by Rainboy blog: https://rainboylv.com github: https://github.com/rainboylvx
 * rbook: -> https://rbook.roj.ac.cn  https://rbook2.roj.ac.cn
 * rainboy的学习导航网站: https://idx.roj.ac.cn
 * create_at: 2026-12-19 09:42
 * update_at: 2026-12-19 09:50
 */
#include <bits/stdc++.h>
using namespace std;

int n; // 待转换的十进制正整数
int r; // 目标进制（2 到 36）

// 通过除 R 取余法将十进制数转换为 R 进制表示
void solve() {
    cin >> n >> r;

    char digits[35]; // 从低位到高位存放转换后的每位字符
    int len = 0;     // 转换后的位数

    while (n > 0) {
        int rem = n % r;
        if (rem < 10) {
            digits[len] = '0' + rem;
        } else {
            // 余数为 10~35 时，依次对应大写字母 A~Z
            digits[len] = 'A' + (rem - 10);
        }
        len++;
        n /= r;
    }

    // 余数先产生低位，所以倒序输出得到最终结果
    for (int i = len - 1; i >= 0; i--) {
        cout << digits[i];
    }
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}
