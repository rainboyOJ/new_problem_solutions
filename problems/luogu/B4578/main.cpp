/**
 * Author by Rainboy blog: https://rainboylv.com github: https://github.com/rainboylvx
 * rbook: -> https://rbook.roj.ac.cn  https://rbook2.roj.ac.cn
 * rainboy的学习导航网站: https://idx.roj.ac.cn
 * create_at: 2026-12-19 09:42
 * update_at: 2026-12-19 09:50
 */
#include <bits/stdc++.h>
using namespace std;

string s; // 输入的一行文本

// 从 start 位置开始向右查找第一次出现连续 need 个空格的起始下标，找不到返回 -1
int find_spaces(int start, int need) {
    int len = (int) s.size();
    for (int i = start; i + need <= len; i++) {
        bool all_space = true;
        for (int j = 0; j < need; j++) {
            if (s[i + j] != ' ') {
                all_space = false;
                break;
            }
        }
        if (all_space) {
            return i;
        }
    }
    return -1;
}

// 按每次递增的连续空格长度依次分割并输出
void solve() {
    int pos = 0;  // 当前剩余字符串的起始下标
    int need = 1; // 本次分割需要连续空格的个数

    while (true) {
        int idx = find_spaces(pos, need);
        if (idx == -1) {
            break;
        }
        // 输出本次分割左侧的子串（可能为空串）
        cout << s.substr(pos, idx - pos) << '\n';
        // 跳过用于分割的 need 个空格，继续处理右侧
        pos = idx + need;
        need++;
    }

    // 输出最后剩余的右侧字符串（若从未分割，这里就是原串本身）
    cout << s.substr(pos) << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    getline(cin, s);
    if (!s.empty() && s.back() == '\r') {
        s.pop_back();
    }
    solve();

    return 0;
}
