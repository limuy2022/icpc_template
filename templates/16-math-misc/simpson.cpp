#include <bits/stdc++.h>
using namespace std;
// 自适应辛普森：透传 fl/fm/fr 复用端中点，每层仅新算 2 点
template <class F>
double asr(const F& f, double l, double r, double eps, double fl, double fm, double fr,
           double whole, int depth) {
    double mid = (l + r) * 0.5;
    double flm = f((l + mid) * 0.5), fmr = f((mid + r) * 0.5);
    double left = (fl + 4.0 * flm + fm) * (mid - l) / 6.0;
    double right = (fm + 4.0 * fmr + fr) * (r - mid) / 6.0;
    // 至少细分 4 层防周期/窄峰早停，光滑时按 1/15 外推修正。
    if (depth <= 0 || (depth <= 16 && fabs(left + right - whole) <= 15.0 * eps))
        return left + right + (left + right - whole) / 15.0;
    return asr(f, l, mid, eps * 0.5, fl, flm, fm, left, depth - 1) +
           asr(f, mid, r, eps * 0.5, fm, fmr, fr, right, depth - 1);
}
template <class F> double integrate(const F& f, double l, double r, double eps = 1e-8) {
    double fl = f(l), fm = f((l + r) * 0.5), fr = f(r);
    double whole = (fl + 4.0 * fm + fr) * (r - l) / 6.0;
    return asr(f, l, r, eps, fl, fm, fr, whole, 20);
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
