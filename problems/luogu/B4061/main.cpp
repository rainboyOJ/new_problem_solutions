/**
 * Author by Rainboy blog: https://rainboylv.com github: https://github.com/rainboylvx
 * rbook: -> https://rbook.roj.ac.cn  https://rbook2.roj.ac.cn
 * rainboy的学习导航网站: https://idx.roj.ac.cn
 * create_at: 2026-11-27 20:09
 * update_at: 2026-11-27 20:12
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long a;
    int b;
    if (!(cin >> a >> b)) return 0;

    // 1. a * 2^b
    cout << (a << b) << "\n";

    // 2. a / 2^b (向下取整)
    cout << (a >> b) << "\n";

    // 3. a 的二进制第 b 位
    cout << ((a >> b) & 1LL) << "\n";

    // 4. 将第 b 位设为 0
    cout << (a & ~(1LL << b)) << "\n";

    // 5. 将第 b 位设为 1
    cout << (a | (1LL << b)) << "\n";

    // 6. 将第 b 位取反
    cout << (a ^ (1LL << b)) << "\n";

    return 0;
}
