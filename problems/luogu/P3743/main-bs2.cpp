/**
 * Author by Rainboy blog: https://rainboylv.com github: https://github.com/rainboylvx
 * rbook: -> https://rbook.roj.ac.cn  https://rbook2.roj.ac.cn
 * rainboy的学习导航网站: https://idx.roj.ac.cn
 * create_at: 2026-12-05 09:57
 * update_at: 2026-12-05 09:57
 */
/* P3743 小鸟的设备 */
/* 实数二分 + 随手记账法：二分最大供电时间，合法时记账并向右扩。 */

#include <iomanip>
#include <iostream>
using namespace std;

const int MAXN = 100005;

int n;
long long charger_power;
long long use_rate[MAXN];
long long stored_energy[MAXN];

// 判断能否支撑 seconds 秒
bool check(double seconds) {
    double available = charger_power * seconds;
    double needed = 0.0;

    for (int i = 1; i <= n; i++) {
        double lack = use_rate[i] * seconds - stored_energy[i];
        if (lack > 0.0) {
            needed += lack;
            if (needed > available) return false;
        }
    }

    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> charger_power;

    long long total_use = 0;
    long long total_stored = 0;
    for (int i = 1; i <= n; i++) {
        cin >> use_rate[i] >> stored_energy[i];
        total_use += use_rate[i];
        total_stored += stored_energy[i];
    }

    if (total_use <= charger_power) {
        cout << -1 << '\n';
        return 0;
    }

    double l = 0.0;
    double r = static_cast<double>(total_stored) / (total_use - charger_power);
    double ans = 0.0;

    for (int iter = 1; iter <= 100; iter++) {
        double mid = (l + r) / 2.0;
        if (check(mid)) {
            ans = mid; // mid 可行，立即记账
            l = mid;   // 贪心向右寻找更长的供电时间
        } else {
            r = mid;   // 电量不足，向左缩短时间
        }
    }

    cout << fixed << setprecision(10) << ans << '\n';
    return 0;
}
