/**
 * Author by Rainboy blog: https://rainboylv.com github: https://github.com/rainboylvx
 * rbook: -> https://rbook.roj.ac.cn  https://rbook2.roj.ac.cn
 * rainboy的学习导航网站: https://idx.roj.ac.cn
 * create_at: 2026-12-05 09:57
 * update_at: 2026-12-05 09:57
 */
/* P1024 [NOIP 2001 提高组] 一元三次方程求解 */
/* 在长度为 1 的闭区间上用随手记账法进行实数二分，寻找方程的三个实根。 */

#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>
using namespace std;

const double EPS = 1e-10;

double a, b, c, d;

double f(double x) {
    return ((a * x + b) * x + c) * x + d;
}

bool is_zero_at(double x, double value) {
    double abs_x = fabs(x);
    double scale = ((fabs(a) * abs_x + fabs(b)) * abs_x + fabs(c)) * abs_x + fabs(d);
    return fabs(value) <= EPS * scale;
}

// 在闭区间 [l, r]（已知 f(l) 与 f(r) 异号）上用随手记账法二分求根
double bs_root(double l, double r) {
    double fl = f(l);
    double ans = l; // 记账变量：记录当前收敛到的根位置

    for (int iter = 1; iter <= 100; iter++) {
        double mid = (l + r) / 2.0;
        double fmid = f(mid);
        if (fl * fmid <= 0) {
            ans = mid; // 根在 [l, mid] 内，记账并向左收缩
            r = mid;
        } else {
            ans = mid; // 根在 [mid, r] 内，记账并向右收缩
            l = mid;
            fl = fmid;
        }
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> a >> b >> c >> d;

    vector<double> roots;
    for (int i = -100; i < 100; i++) {
        double l = i;
        double r = i + 1;
        double fl = f(l);
        double fr = f(r);

        // 整数根只在其作为左端点时记录，避免与下一段重复
        if (is_zero_at(l, fl)) {
            roots.push_back(l);
        } else if (!is_zero_at(r, fr) && fl * fr < 0) {
            roots.push_back(bs_root(l, r));
        }
    }

    if (is_zero_at(100.0, f(100.0))) {
        roots.push_back(100.0);
    }

    cout << fixed << setprecision(2);
    for (int i = 0; i < 3; i++) {
        double root = roots[i];
        if (fabs(root) < 0.0005) root = 0.0;
        if (i > 0) cout << ' ';
        cout << root;
    }
    cout << '\n';

    return 0;
}
