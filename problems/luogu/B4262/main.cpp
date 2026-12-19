/**
 * Author by Rainboy blog: https://rainboylv.com github: https://github.com/rainboylvx
 * rbook: -> https://rbook.roj.ac.cn  https://rbook2.roj.ac.cn
 * rainboy的学习导航网站: https://idx.roj.ac.cn
 * create_at: 2026-12-19 09:42
 * update_at: 2026-12-19 09:50
 */
#include <bits/stdc++.h>
using namespace std;

int n;                  // 单词个数
map<string, int> freq;  // 记录每个小写单词出现的次数

// 把单词中的大写字母全部转成小写
string to_lower(string word) {
    for (int i = 0; i < (int) word.size(); i++) {
        if (word[i] >= 'A' && word[i] <= 'Z') {
            word[i] = word[i] - 'A' + 'a';
        }
    }
    return word;
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; i++) {
        string word;
        cin >> word;
        word = to_lower(word);
        freq[word]++;
    }

    string best_word;
    int max_cnt = 0; // 当前最多的出现次数
    for (const auto &item : freq) {
        if (item.second > max_cnt) {
            max_cnt = item.second;
            best_word = item.first;
        }
    }

    cout << best_word << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}
