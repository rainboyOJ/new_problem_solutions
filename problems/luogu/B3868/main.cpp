/**
 * Author by Rainboy blog: https://rainboylv.com github: https://github.com/rainboylvx
 * rbook: -> https://rbook.roj.ac.cn  https://rbook2.roj.ac.cn
 * rainboy的学习导航网站: https://idx.roj.ac.cn
 * create_at: 2026-12-19 09:42
 * update_at: 2026-12-19 09:50
 */
#include <bits/stdc++.h>
using namespace std;

int n; // 需要判断的字符串数量

// 把数字或大写字母字符转换成它代表的数值
int char_to_val(char ch) {
    if (ch >= '0' && ch <= '9') {
        return ch - '0';
    }
    return ch - 'A' + 10;
}

// 判断字符串 s 是否可能是 base 进制数（所有位数值都必须严格小于 base）
bool can_be_base(const string &s, int base) {
    for (char ch : s) {
        if (char_to_val(ch) >= base) {
            return false;
        }
    }
    return true;
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; i++) {
        string s;
        cin >> s;
        cout << (can_be_base(s, 2) ? 1 : 0) << ' '
             << (can_be_base(s, 8) ? 1 : 0) << ' '
             << (can_be_base(s, 10) ? 1 : 0) << ' '
             << (can_be_base(s, 16) ? 1 : 0) << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}
