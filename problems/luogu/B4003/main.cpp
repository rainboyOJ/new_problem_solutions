/**
 * Author by Rainboy blog: https://rainboylv.com github: https://github.com/rainboylvx
 * rbook: -> https://rbook.roj.ac.cn  https://rbook2.roj.ac.cn
 * rainboy的学习导航网站: https://idx.roj.ac.cn
 * create_at: 2026-12-19 09:42
 * update_at: 2026-12-19 09:50
 */
#include <bits/stdc++.h>
using namespace std;

int n; // 字母向右移动的偏移量

// 依次计算 26 个大写字母向后循环偏移 n 位后的新字母
void solve() {
    cin >> n;
    for (int i = 0; i < 26; i++) {
        // 用取模实现首尾相接的循环移位
        char shifted = 'A' + (i + n) % 26;
        cout << shifted;
    }
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}
