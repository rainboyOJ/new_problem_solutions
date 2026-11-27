#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long a;
    int b;
    if (!(cin >> a >> b)) return 0;

    // 1. a * 2^b
    long long mul = a;
    for (int i = 0; i < b; ++i) mul *= 2;
    cout << mul << "\n";

    // 2. a / 2^b
    long long div_val = a;
    for (int i = 0; i < b; ++i) div_val /= 2;
    cout << div_val << "\n";

    // 转换为二进制位串
    vector<int> bits;
    long long tmp = a;
    while (tmp > 0) {
        bits.push_back(tmp % 2);
        tmp /= 2;
    }
    while ((int)bits.size() <= b) {
        bits.push_back(0);
    }

    // 3. 第 b 位
    cout << bits[b] << "\n";

    // 4. 设置为 0
    auto b0 = bits;
    b0[b] = 0;
    long long val0 = 0;
    for (int i = (int)b0.size() - 1; i >= 0; --i) {
        val0 = val0 * 2 + b0[i];
    }
    cout << val0 << "\n";

    // 5. 设置为 1
    auto b1 = bits;
    b1[b] = 1;
    long long val1 = 0;
    for (int i = (int)b1.size() - 1; i >= 0; --i) {
        val1 = val1 * 2 + b1[i];
    }
    cout << val1 << "\n";

    // 6. 取反
    auto b2 = bits;
    b2[b] ^= 1;
    long long val2 = 0;
    for (int i = (int)b2.size() - 1; i >= 0; --i) {
        val2 = val2 * 2 + b2[i];
    }
    cout << val2 << "\n";

    return 0;
}
