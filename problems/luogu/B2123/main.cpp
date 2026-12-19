/**
 * Author by Rainboy blog: https://rainboylv.com github: https://github.com/rainboylvx
 * rbook: -> https://rbook.roj.ac.cn  https://rbook2.roj.ac.cn
 * rainboy的学习导航网站: https://idx.roj.ac.cn
 * create_at: 2026-12-19 09:42
 * update_at: 2026-12-19 09:50
 */
#include <bits/stdc++.h>
using namespace std;

string s; // 输入的数字字符串

// 统计连续相同字符并输出 p 型编码
void solve() {
    int len = (int) s.size();
    int cnt = 1; // 当前这一段连续相同字符的数量

    for (int i = 0; i < len; i++) {
        if (i + 1 < len && s[i] == s[i + 1]) {
            // 和后一个字符相同，累加次数
            cnt++;
        } else {
            // 到达连续段的末尾，输出“次数 + 字符”，并重置计数
            cout << cnt << s[i];
            cnt = 1;
        }
    }
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> s;
    solve();

    return 0;
}
