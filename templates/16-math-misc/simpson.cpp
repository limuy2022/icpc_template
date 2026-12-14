#include <bits/stdc++.h>
using namespace std;
// 自适应辛普森积分：求 \int_l^r f(x) dx，适用于曲线面积/圆并等光滑或分段光滑函数
template <class F> double simpson_est(const F& f, double l, double r) {
    return (f(l) + 4.0 * f((l + r) * 0.5) + f(r)) * (r - l) / 6.0;
}
template <class F>
double asr(const F& f, double l, double r, double eps, double whole, int depth) {
    double mid = (l + r) * 0.5;
    double left = simpson_est(f, l, mid), right = simpson_est(f, mid, r);
    // 光滑时步长减半，主误差约缩为 1/16，两次估计之差除以 15 作修正。
    if (depth <= 0 || fabs(left + right - whole) <= 15.0 * eps)
        return left + right + (left + right - whole) / 15.0;
    return asr(f, l, mid, eps * 0.5, left, depth - 1) +
           asr(f, mid, r, eps * 0.5, right, depth - 1);
}
template <class F> double integrate(const F& f, double l, double r, double eps = 1e-8) {
    return asr(f, l, r, eps, simpson_est(f, l, r), 20);
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
