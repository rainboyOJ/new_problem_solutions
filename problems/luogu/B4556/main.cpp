/**
 * Author by Rainboy blog: https://rainboylv.com github: https://github.com/rainboylvx
 * rbook: -> https://rbook.roj.ac.cn  https://rbook2.roj.ac.cn
 * rainboy的学习导航网站: https://idx.roj.ac.cn
 * create_at: 2026-12-19 09:42
 * update_at: 2026-12-19 09:50
 */
#include <bits/stdc++.h>
using namespace std;

int n;      // 字符串长度
string s;   // 输入的字符串

// 按照规则逐个转换字符
void solve() {
    for (int i = 0; i < n; i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') {
            // 大写字母转成对应的小写字母
            s[i] = s[i] - 'A' + 'a';
        } else if (s[i] >= 'a' && s[i] <= 'z') {
            // 小写字母转成对应的大写字母
            s[i] = s[i] - 'a' + 'A';
        } else if (s[i] >= '0' && s[i] <= '9') {
            // 数字字符替换成 '*'
            s[i] = '*';
        }
    }
    cout << s << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> s;
    solve();

    return 0;
}
