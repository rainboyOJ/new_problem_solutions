/**
 * Author by Rainboy blog: https://rainboylv.com github: https://github.com/rainboylvx
 * rbook: -> https://rbook.roj.ac.cn  https://rbook2.roj.ac.cn
 * rainboy的学习导航网站: https://idx.roj.ac.cn
 * create_at: 2026-12-05 09:57
 * update_at: 2026-12-05 09:57
 */
/* P1163 银行贷款 */
/* 实数二分 + 随手记账法：二分月利率，求还清贷款时剩余本金 <= 0 的最大利率。 */

#include <iomanip>
#include <iostream>
using namespace std;

double principal; // 贷款本金
double payment;   // 每月还款额
int months;       // 还款月数

// 判断月利率为 rate 时，months 个月后是否已经还清（剩余本金 <= 0）
bool check(double rate) {
    double balance = principal;
    for (int i = 1; i <= months; i++) {
        balance = balance * (1.0 + rate) - payment;
    }
    return balance <= 0.0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> principal >> payment >> months;

    // 利率越高剩余本金越大；在 [0, 3.0] 上用随手记账法求最大合法利率
    double l = 0.0, r = 3.0;
    double ans = 0.0;
    for (int iter = 1; iter <= 100; iter++) {
        double mid = (l + r) / 2.0;
        if (check(mid)) {
            ans = mid; // mid 可行，立即记账
            l = mid;   // 贪心向右寻找更大的利率
        } else {
            r = mid;   // 还不清，向左降低利率
        }
    }

    cout << fixed << setprecision(1) << ans * 100.0 << '\n';
    return 0;
}
