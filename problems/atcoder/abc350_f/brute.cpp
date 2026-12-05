/**
 * Author by Rainboy blog: https://rainboylv.com github: https://github.com/rainboylvx
 * rbook: -> https://rbook.roj.ac.cn  https://rbook2.roj.ac.cn
 * rainboy的学习导航网站: https://idx.roj.ac.cn
 * create_at: 2026-12-01 15:24
 * update_at: 2026-12-01 15:46
 */
// brute.cpp：小数据暴力解，使用栈逐对弹入弹出并直接反转翻转，时间复杂度 O(|S|^2)。
#include <bits/stdc++.h>
using namespace std;

char toggle_case(char c) {
    if (c >= 'a' && c <= 'z') {
        return c - 'a' + 'A';
    }
    return c - 'A' + 'a';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    string stk;
    for (char c : s) {
        if (c != ')') {
            stk.push_back(c);
        } else {
            // 从栈顶弹出到匹配的 '(' 为止，弹出的顺序恰好就是反转后的顺序
            string tmp;
            while (stk.back() != '(') {
                tmp.push_back(toggle_case(stk.back()));
                stk.pop_back();
            }
            stk.pop_back(); // 弹出匹配的 '('
            stk += tmp;     // 把处理好的子串压回栈中
        }
    }

    cout << stk << "\n";
    return 0;
}
