/**
 * Author by Rainboy blog: https://rainboylv.com github: https://github.com/rainboylvx
 * rbook: -> https://rbook.roj.ac.cn  https://rbook2.roj.ac.cn
 * rainboy的学习导航网站: https://idx.roj.ac.cn
 * create_at: 2026-12-01 15:56
 * update_at: 2026-12-01 15:56
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 5e5 + 5;

struct Node {
    bool is_opt; // true 表示括号对应的 opt 节点（反转且翻转大小写），false 表示字母叶子或虚拟根
    char ch;     // 当节点为字母叶子时保存原始字符
};

Node tree[MAXN];
vector<int> children[MAXN]; // children[u]：节点 u 按原串从左到右排列的子节点编号
int stk[MAXN];              // 建树时维护当前所在的父节点编号栈
int node_cnt = 0;
string ans;

// 翻转单个英文字母的大小写
char toggle_case(char c) {
    if (c >= 'a' && c <= 'z') {
        return c - 'a' + 'A';
    }
    return c - 'A' + 'a';
}

// 在表达式树上 DFS；flip 表示从祖先下放下来的累计翻转奇偶性（0 不翻，1 翻转）
void dfs(int u, int flip) {
    // 字母叶子（1 号为虚拟根，非叶子）直接按当前奇偶性决定是否翻转大小写
    if (u != 1 && !tree[u].is_opt) {
        ans.push_back(flip ? toggle_case(tree[u].ch) : tree[u].ch);
        return;
    }

    // 经过 opt 节点时翻转下放标记，相邻两层 opt 会在此抵消
    int next_flip = tree[u].is_opt ? (flip ^ 1) : flip;

    if (next_flip == 0) {
        // 偶数层已抵消：正序遍历子节点
        for (int v : children[u]) {
            dfs(v, next_flip);
        }
    } else {
        // 奇数层未抵消：倒序遍历子节点
        for (int i = static_cast<int>(children[u].size()) - 1; i >= 0; --i) {
            dfs(children[u][i], next_flip);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    // 1 号节点作为虚拟根节点，本身不带 opt 标记
    int root = ++node_cnt;
    tree[root] = {false, '\0'};

    int top = 0;
    stk[++top] = root;

    // 扫描字符串，显式构建表达式树
    for (char c : s) {
        if (c == '(') {
            int u = ++node_cnt;
            tree[u] = {true, '\0'};
            children[stk[top]].push_back(u);
            stk[++top] = u;
        } else if (c == ')') {
            --top;
        } else {
            int u = ++node_cnt;
            tree[u] = {false, c};
            children[stk[top]].push_back(u);
        }
    }

    ans.reserve(s.size());
    dfs(root, 0);
    cout << ans << "\n";

    return 0;
}
