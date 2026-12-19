/**
 * Author by Rainboy blog: https://rainboylv.com github: https://github.com/rainboylvx
 * rbook: -> https://rbook.roj.ac.cn  https://rbook2.roj.ac.cn
 * rainboy的学习导航网站: https://idx.roj.ac.cn
 * create_at: 2026-12-19 09:42
 * update_at: 2026-12-19 09:50
 */
#include <bits/stdc++.h>
using namespace std;

long long n;   // 小猫数量
long long rem; // 每次分鱼后扔入海中的鱼数

// 从最后一只小猫拿走的鱼数出发，从小到大枚举并倒推验证
void solve() {
    cin >> n >> rem;

    for (long long last_share = 1; ; last_share++) {
        // 第 n 只小猫分鱼前，堆里至少有 last_share * n + rem 条鱼
        long long fish = last_share * n + rem;
        bool ok = true;

        // 倒推第 n-1 只到第 1 只小猫分鱼前的总数
        for (int cat = (int) n - 1; cat >= 1; cat--) {
            // 上一只小猫拿走 1 份后留下 n-1 份，所以当前鱼数必须能被 n-1 整除
            if (fish % (n - 1) != 0) {
                ok = false;
                break;
            }
            fish = fish / (n - 1) * n + rem;
        }

        if (ok) {
            cout << fish << '\n';
            return;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}
