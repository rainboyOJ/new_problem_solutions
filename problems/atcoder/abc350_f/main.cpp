/**
 * Author by Rainboy blog: https://rainboylv.com github: https://github.com/rainboylvx
 * rbook: -> https://rbook.roj.ac.cn  https://rbook2.roj.ac.cn
 * rainboy的学习导航网站: https://idx.roj.ac.cn
 * create_at: 2026-12-01 15:24
 * update_at: 2026-12-01 15:45
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 5e5 + 5;

string s;
int match_pos[MAXN]; // match_pos[i]：与下标 i 的括号相匹配的另一侧括号下标
int stk[MAXN];       // 匹配括号用的栈，保存左括号下标
int top = 0;
string ans;

// 翻转单个英文字母的大小写
char toggle_case(char c) {
    if (c >= 'a' && c <= 'z') {
        return c - 'a' + 'A';
    }
    return c - 'A' + 'a';
}

// 在表达式树对应区间 [l, r] 上 DFS；flip = 1 表示当前处于奇数层翻转状态，0 表示偶数层（已抵消）
void dfs(int l, int r, int flip) {
    if (flip == 0) {
        // 偶数层：不翻转，从左到右依次处理子节点
        for (int i = l; i <= r; ++i) {
            if (s[i] == '(') {
                dfs(i + 1, match_pos[i] - 1, 1); // 进入一层括号，翻转状态取反
                i = match_pos[i];                // 跳过整棵括号子树
            } else {
                ans.push_back(s[i]);
            }
        }
    } else {
        // 奇数层：整体反转，从右到左依次处理子节点，并翻转叶子字母的大小写
        for (int i = r; i >= l; --i) {
            if (s[i] == ')') {
                dfs(match_pos[i] + 1, i - 1, 0); // 再次进入括号，翻转效果抵消
                i = match_pos[i];                // 跳过整棵括号子树
            } else {
                ans.push_back(toggle_case(s[i]));
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> s;
    int n = static_cast<int>(s.size());

    // 预处理每对匹配括号的左右位置
    for (int i = 0; i < n; ++i) {
        if (s[i] == '(') {
            stk[++top] = i;
        } else if (s[i] == ')') {
            int l = stk[top--];
            match_pos[l] = i;
            match_pos[i] = l;
        }
    }

    ans.reserve(n);
    dfs(0, n - 1, 0);
    cout << ans << "\n";

    return 0;
}
